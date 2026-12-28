#!/usr/bin/env bash

generate_health_report() {
    local directory="$1" timestamp temporary output suffix cpu_snapshot
    timestamp="$(date '+%Y%m%d_%H%M%S')"

    if ! mkdir -p -- "$directory"; then
        printf 'Cannot create report directory: %s\n' "$directory" >&2
        return 1
    fi

    # mktemp supplies a unique suffix, so two reports created in one second
    # cannot overwrite each other. mv publishes a complete same-directory file.
    temporary="$(mktemp -- "$directory/.system_health_${timestamp}.XXXXXX")" || {
        printf 'Could not create a temporary health report in %s.\n' "$directory" >&2
        return 1
    }
    suffix="${temporary##*.}"
    output="$directory/system_health_${timestamp}_${suffix}.txt"

    if ! {
        printf 'SYSTEM HEALTH REPORT\nGenerated: %s\n' "$(date '+%Y-%m-%d %H:%M:%S %z')"
        printf '\n[SYSTEM]\n'
        printf 'Hostname: %s\nKernel: %s\nUptime: %s\n' \
            "$(hostname 2>/dev/null || printf 'unavailable')" \
            "$(uname -r 2>/dev/null || printf 'unavailable')" \
            "$(uptime -p 2>/dev/null || cat /proc/uptime)"
        printf '\n[CPU]\n'
        if cpu_snapshot="$(cpu_usage_percent)"; then
            printf 'Usage snapshot: %s%%\n' "$cpu_snapshot"
        else
            printf 'CPU statistics unavailable\n'
        fi
        ps -eo pid,user,pcpu,pmem,comm --sort=-pcpu | head -n 6 || true
        printf '\n[MEMORY]\n'
        free -h || true
        printf '\n[DISK]\n'
        df -h -P -x tmpfs -x devtmpfs -x squashfs || true
    } > "$temporary"; then
        printf 'Failed to write health report.\n' >&2
        rm -f -- "$temporary"
        return 1
    fi

    if ! mv -- "$temporary" "$output"; then
        printf 'Could not publish health report: %s\n' "$output" >&2
        rm -f -- "$temporary"
        return 1
    fi

    log_event "Generated system health report: $output"
    printf 'Report generated: %s\n' "$output"
}

#!/usr/bin/env bash

generate_health_report() {
    local directory="$1" timestamp output
    timestamp="$(date '+%Y%m%d_%H%M%S')"
    mkdir -p -- "$directory" || { printf 'Cannot create report directory: %s\n' "$directory" >&2; return 1; }
    output="$directory/system_health_${timestamp}.txt"
    {
        printf 'SYSTEM HEALTH REPORT\nGenerated: %s\n' "$(date '+%Y-%m-%d %H:%M:%S %z')"
        printf '\n[SYSTEM]\n'
        printf 'Hostname: %s\nKernel: %s\nUptime: %s\n' "$(hostname)" "$(uname -r)" "$(uptime -p 2>/dev/null || cat /proc/uptime)"
        printf '\n[CPU]\n'
        cpu_usage_percent | sed 's/^/Usage snapshot: /; s/$/%/' || printf 'CPU statistics unavailable\n'
        ps -eo pid,user,pcpu,pmem,comm --sort=-pcpu | head -n 6
        printf '\n[MEMORY]\n'
        free -h || true
        printf '\n[DISK]\n'
        df -h -P -x tmpfs -x devtmpfs -x squashfs || true
    } > "$output" || { printf 'Failed to write report.\n' >&2; return 1; }
    log_event "Generated system health report: $output"
    printf 'Report generated: %s\n' "$output"
}

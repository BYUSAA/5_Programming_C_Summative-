#!/usr/bin/env bash

cpu_usage_percent() {
    local total_before idle_before total_after idle_after total_delta idle_delta
    local first_sample second_sample

    if [[ ! -r /proc/stat ]]; then
        printf 'unavailable\n'
        return 1
    fi

    # Linux guest/guest_nice values are already included in user/nice. Sum
    # user through steal only (fields 2-9) to avoid counting guest time twice.
    first_sample="$(awk '
        /^cpu / {
            total = 0
            for (i = 2; i <= 9 && i <= NF; i++) total += $i
            print total, $5 + $6
            found = 1
            exit
        }
        END { if (!found) exit 1 }
    ' /proc/stat)" || {
        printf 'unavailable\n'
        return 1
    }
    read -r total_before idle_before <<< "$first_sample"
    sleep 1
    second_sample="$(awk '
        /^cpu / {
            total = 0
            for (i = 2; i <= 9 && i <= NF; i++) total += $i
            print total, $5 + $6
            found = 1
            exit
        }
        END { if (!found) exit 1 }
    ' /proc/stat)" || {
        printf 'unavailable\n'
        return 1
    }
    read -r total_after idle_after <<< "$second_sample"

    if [[ ! "$total_before" =~ ^[0-9]+$ || ! "$idle_before" =~ ^[0-9]+$ ||
          ! "$total_after" =~ ^[0-9]+$ || ! "$idle_after" =~ ^[0-9]+$ ]]; then
        printf 'unavailable\n'
        return 1
    fi

    total_delta=$((total_after - total_before))
    idle_delta=$((idle_after - idle_before))
    if (( total_delta <= 0 || idle_delta < 0 )); then
        printf 'unavailable\n'
        return 1
    fi

    awk -v total="$total_delta" -v idle="$idle_delta" '
        BEGIN {
            usage = (total - idle) * 100 / total
            if (usage < 0) usage = 0
            if (usage > 100) usage = 100
            printf "%.2f", usage
        }
    '
}

monitor_cpu() {
    local usage threshold
    print_section 'CPU UTILIZATION (1-second sample)'
    if ! usage="$(cpu_usage_percent)"; then
        printf 'CPU statistics are unavailable on this system.\n' >&2
        log_event 'CPU monitoring unavailable'
        return 1
    fi
    printf 'CPU utilization: %s%%\n' "$usage"
    printf 'Top CPU processes:\n'
    ps -eo pid,user,pcpu,pmem,comm --sort=-pcpu | head -n 11 || true
    threshold="$(read_threshold CPU "\${CPU_THRESHOLD:-80}")" || return 1
    if awk -v usage="$usage" -v threshold="$threshold" 'BEGIN { exit !(usage > threshold) }'; then
        printf 'WARNING: CPU usage is above %s%%.\n' "$threshold"
        log_event "CPU warning: \${usage}% exceeded \${threshold}% threshold"
    else
        printf 'CPU usage is within the configured threshold (%s%%).\n' "$threshold"
        log_event "CPU usage \${usage}%; threshold \${threshold}%"
    fi
}

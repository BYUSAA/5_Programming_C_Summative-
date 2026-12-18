#!/usr/bin/env bash

monitor_memory() {
    local total used available percent threshold
    print_section 'MEMORY UTILIZATION'
    if ! command_exists free; then
        printf 'The free command is unavailable.\n' >&2
        log_event 'Memory monitoring unavailable: free command missing'
        return 1
    fi
    read -r total used available < <(free -b | awk '/^Mem:/ {print $2, $3, $7}')
    if [[ -z "${total:-}" || "$total" -le 0 ]]; then
        printf 'Could not read memory statistics.\n' >&2
        return 1
    fi
    percent="$(awk -v used="$used" -v total="$total" 'BEGIN {printf "%.2f", used*100/total}')"
    printf 'Total: %s bytes\nUsed: %s bytes\nAvailable: %s bytes\nUtilization: %s%%\n' "$total" "$used" "$available" "$percent"
    threshold="$(read_threshold MEMORY "${MEMORY_THRESHOLD:-80}")" || return 1
    if awk -v p="$percent" -v t="$threshold" 'BEGIN {exit !(p>t)}'; then
        printf 'WARNING: Memory use exceeds %s%%.\n' "$threshold"
        log_event "Memory warning: ${percent}% exceeded ${threshold}% threshold"
    else
        printf 'Memory use is within threshold (%s%%).\n' "$threshold"
        log_event "Memory utilization ${percent}%"
    fi
}

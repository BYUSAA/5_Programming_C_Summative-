#!/usr/bin/env bash

display_system_info() {
    print_section 'SYSTEM INFORMATION'
    printf 'Hostname: %s\n' "$(hostname 2>/dev/null || printf 'unavailable')"
    if [[ -r /etc/os-release ]]; then
        # shellcheck source=/dev/null
        source /etc/os-release
        printf 'Operating system: %s\n' "${PRETTY_NAME:-unknown}"
    else
        printf 'Operating system: unavailable (/etc/os-release missing)\n'
    fi
    printf 'Kernel: %s\n' "$(uname -r 2>/dev/null || printf 'unavailable')"
    printf 'Architecture: %s\n' "$(uname -m 2>/dev/null || printf 'unavailable')"
    printf 'Current date/time: %s\n' "$(date '+%Y-%m-%d %H:%M:%S %z')"
    printf 'Uptime: %s\n' "$(uptime -p 2>/dev/null || awk '{print int($1/86400) " days " int(($1%86400)/3600) " hours"}' /proc/uptime)"
    log_event 'Displayed system information'
}

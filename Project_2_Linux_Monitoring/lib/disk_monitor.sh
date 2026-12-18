#!/usr/bin/env bash

monitor_disk() {
    local threshold
    print_section 'DISK UTILIZATION'
    require_command df || return 1
    df -P -x tmpfs -x devtmpfs -x squashfs -h
    threshold="$(read_threshold DISK "${DISK_THRESHOLD:-85}")" || return 1
    while read -r filesystem blocks used available percent mountpoint; do
        [[ "$percent" =~ ^[0-9]+%$ ]] || continue
        local value="${percent%%%}"
        if (( value >= threshold )); then
            printf 'WARNING: %s is %s full (threshold %s%%).\n' "$mountpoint" "$percent" "$threshold"
            log_event "Disk warning: $mountpoint is $percent full"
        fi
    done < <(df -P -x tmpfs -x devtmpfs -x squashfs | tail -n +2)
    log_event "Displayed disk utilization; warning threshold ${threshold}%"
}

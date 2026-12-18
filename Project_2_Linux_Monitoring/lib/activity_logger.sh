#!/usr/bin/env bash

log_event() {
    local message="$*" timestamp
    timestamp="$(date '+%Y-%m-%d %H:%M:%S %z')"
    mkdir -p -- "$(dirname -- "$LOG_FILE")"
    printf '[%s] %s\n' "$timestamp" "$message" >> "$LOG_FILE"
}

view_activity_log() {
    local path="$1"
    print_section 'ACTIVITY HISTORY'
    if [[ ! -f "$path" ]]; then
        printf 'No activity log exists yet.\n'
        return 0
    fi
    if [[ ! -r "$path" ]]; then
        printf 'Cannot read activity log: %s\n' "$path" >&2
        log_event "Failed to read activity log: $path"
        return 1
    fi
    cat -- "$path"
}

clear_activity_log() {
    local path="$1" answer
    printf 'Clear activity log %s? Type YES to confirm: ' "$path"
    IFS= read -r answer || return 1
    if [[ "$answer" != 'YES' ]]; then
        printf 'Log was not cleared.\n'
        log_event 'Activity log clear cancelled'
        return 0
    fi
    if ! : > "$path"; then
        printf 'Could not clear activity log.\n' >&2
        return 1
    fi
    log_event 'Activity log cleared after confirmation'
    printf 'Activity log cleared.\n'
}

#!/usr/bin/env bash

view_system_logs() {
    local limit="${SYSTEM_LOG_LINES:-50}"
    local requested_file="${SYSTEM_LOG_FILE:-}"
    local output candidate

    print_section 'SYSTEM LOG INSPECTION'
    if [[ ! "$limit" =~ ^[0-9]+$ ]] || (( limit < 1 || limit > 500 )); then
        printf 'SYSTEM_LOG_LINES must be between 1 and 500; using 50.\n'
        limit=50
    fi

    # An explicit file path makes the operation testable and lets users inspect
    # a permitted application/system log without requiring elevated privileges.
    if [[ -n "$requested_file" ]]; then
        if [[ -r "$requested_file" && -f "$requested_file" ]]; then
            tail -n "$limit" -- "$requested_file"
            log_event "Viewed system log file: $requested_file"
            return 0
        fi
        printf 'System log file is not readable: %s\n' "$requested_file" >&2
        log_event "Could not read requested system log: $requested_file"
        return 1
    fi

    if command_exists journalctl; then
        if output="$(journalctl --no-pager --output=short-iso -n "$limit" 2>&1)"; then
            if [[ -n "$output" ]]; then
                printf '%s\n' "$output"
            else
                printf 'The journal contains no entries.\n'
            fi
            log_event "Viewed the last $limit system journal entries"
            return 0
        fi
        printf 'journalctl could not read the system journal; checking traditional log files.\n'
    fi

    for candidate in /var/log/syslog /var/log/messages; do
        if [[ -r "$candidate" && -f "$candidate" ]]; then
            tail -n "$limit" -- "$candidate"
            log_event "Viewed system log file: $candidate"
            return 0
        fi
    done

    printf 'No readable system log source was found. Try setting SYSTEM_LOG_FILE to a readable log path.\n' >&2
    log_event 'System log inspection unavailable: no readable journal or log file'
    return 1
}

#!/usr/bin/env bash

view_or_search_processes() {
    local query
    print_section 'RUNNING PROCESSES'
    ps -eo pid,user,pcpu,pmem,stat,comm --sort=-pcpu | head -n 21
    printf 'Enter process name or PID to search (blank to return): '
    IFS= read -r query || return 1
    [[ -z "$query" ]] && return 0
    if [[ "$query" =~ ^[0-9]+$ ]]; then
        ps -p "$query" -o pid,user,pcpu,pmem,stat,comm || printf 'No process with PID %s found.\n' "$query"
    else
        ps -eo pid,user,pcpu,pmem,stat,comm | awk -v q="$query" 'NR==1 || tolower($0) ~ tolower(q)'
    fi
    log_event "Searched processes: $query"
}

is_protected_pid() {
    local pid="$1"
    local decimal_pid
    [[ "$pid" =~ ^[0-9]+$ ]] || return 0
    # Linux PIDs are small integers. Reject oversized values before Bash arithmetic.
    [[ "${#pid}" -le 10 ]] || return 0
    decimal_pid=$((10#$pid))
    (( decimal_pid <= 1 || decimal_pid == $$ ||
       decimal_pid == BASHPID || decimal_pid == PPID ))
}

terminate_process_safely() {
    local pid owner current answer confirmed_owner
    print_section 'SAFE PROCESS TERMINATION'

    # A root shell can signal critical services even when they are not owned by
    # an ordinary user. Refuse termination entirely when the monitor is elevated.
    if (( EUID == 0 )); then
        printf 'Process termination is disabled when running as root. Start the monitor as a normal user.\n' >&2
        log_event 'Blocked process termination because the monitor is running as root'
        return 1
    fi

    printf 'PID to terminate: '
    IFS= read -r pid || return 1
    if [[ ! "$pid" =~ ^[1-9][0-9]*$ || "${#pid}" -gt 10 ]]; then
        printf 'Invalid PID.\n' >&2
        log_event "Rejected invalid PID: $pid"
        return 1
    fi
    if is_protected_pid "$pid"; then
        printf 'Refusing to terminate a protected process (PID %s).\n' "$pid" >&2
        log_event "Blocked termination of protected PID $pid"
        return 1
    fi
    if ! kill -0 "$pid" 2>/dev/null; then
        printf 'PID %s does not exist or is not accessible.\n' "$pid"
        log_event "Termination requested for unavailable PID $pid"
        return 1
    fi
    owner="$(ps -o user= -p "$pid" 2>/dev/null | xargs)"
    current="$(id -un)"
    if [[ -z "$owner" || "$owner" != "$current" ]]; then
        printf 'Refusing to terminate PID %s: it is owned by %s, not %s.\n' "$pid" "${owner:-unknown}" "$current" >&2
        log_event "Blocked termination of PID $pid owned by ${owner:-unknown}"
        return 1
    fi

    printf 'Target: '
    ps -p "$pid" -o pid,user,pcpu,pmem,comm
    printf 'Send SIGTERM to PID %s? Type YES to confirm: ' "$pid"
    IFS= read -r answer || return 1
    if [[ "$answer" != 'YES' ]]; then
        printf 'Termination cancelled.\n'
        log_event "Termination cancelled for PID $pid"
        return 0
    fi

    # Recheck existence and ownership immediately before signalling to reduce
    # the risk of acting on a PID that has exited and been reused.
    if ! kill -0 "$pid" 2>/dev/null; then
        printf 'PID %s is no longer running; no signal was sent.\n' "$pid"
        log_event "PID $pid exited before termination"
        return 1
    fi
    confirmed_owner="$(ps -o user= -p "$pid" 2>/dev/null | xargs)"
    if [[ "$confirmed_owner" != "$current" ]]; then
        printf 'PID ownership changed; refusing to send a signal.\n' >&2
        log_event "Ownership changed before terminating PID $pid"
        return 1
    fi

    if kill -TERM "$pid" 2>/dev/null; then
        printf 'SIGTERM sent to PID %s. The process may take time to exit.\n' "$pid"
        log_event "Sent SIGTERM to PID $pid"
    else
        printf 'Could not terminate PID %s; check permissions and process state.\n' "$pid" >&2
        log_event "Failed to terminate PID $pid"
        return 1
    fi
}

#!/usr/bin/env bash

normalize_decimal() {
    local value="$1"

    [[ "$value" =~ ^[0-9]+$ ]] || return 1
    # Normalize leading zeroes so 08 is treated as decimal eight, not octal.
    while [[ "\${#value}" -gt 1 && "\${value:0:1}" == "0" ]]; do
        value="\${value:1}"
    done
    [[ "\${#value}" -le 3 ]] || return 1
    printf '%s' "$((10#$value))"
}

is_number_between() {
    local normalized
    normalized="$(normalize_decimal "$1")" || return 1
    (( normalized >= $2 && normalized <= $3 ))
}

read_menu_choice() {
    local -n destination="$1"
    local value normalized
    printf 'Select an option: '
    IFS= read -r value || return 1
    if ! normalized="$(normalize_decimal "$value")" || [[ "\${#normalized}" -gt 2 ]]; then
        printf 'Please enter a valid menu option.\n'
        log_event "Invalid menu selection: $value"
        destination='-1'
        return 0
    fi
    destination="$normalized"
}

read_threshold() {
    local label="$1" default="$2" value normalized
    printf '%s threshold (0-100, default %s): ' "$label" "$default" >&2
    while true; do
        IFS= read -r value || return 1
        [[ -z "$value" ]] && value="$default"
        if normalized="$(normalize_decimal "$value")" &&
           (( normalized >= 0 && normalized <= 100 )); then
            printf '%s' "$normalized"
            return 0
        fi
        printf 'Threshold must be a whole number from 0 to 100.\n' >&2
        printf '%s threshold (0-100, default %s): ' "$label" "$default" >&2
    done
}

read_report_directory() {
    local default_directory="$1"
    local selected_directory
    printf 'Report directory [%s]: ' "$default_directory" >&2
    IFS= read -r selected_directory || return 1
    [[ -z "$selected_directory" ]] && selected_directory="$default_directory"

    if ! mkdir -p -- "$selected_directory"; then
        printf 'Cannot create report directory: %s\n' "$selected_directory" >&2
        return 1
    fi
    if [[ ! -d "$selected_directory" || ! -w "$selected_directory" ]]; then
        printf 'Report directory is not writable: %s\n' "$selected_directory" >&2
        return 1
    fi
    printf '%s' "$selected_directory"
}

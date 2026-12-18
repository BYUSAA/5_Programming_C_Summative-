#!/usr/bin/env bash

is_number_between() {
    local value="$1" minimum="$2" maximum="$3"
    [[ "$value" =~ ^[0-9]+$ ]] && (( value >= minimum && value <= maximum ))
}

read_menu_choice() {
    local -n destination="$1"
    local value
    printf 'Select an option: '
    IFS= read -r value || return 1
    if [[ ! "$value" =~ ^[0-9]+$ ]]; then
        printf 'Please enter a numeric menu option.\n'
        log_event "Invalid menu selection: $value"
        destination='-1'
        return 0
    fi
    destination="$value"
}

read_threshold() {
    local label="$1" default="$2" value
    while true; do
        printf '%s threshold (0-100, default %s): ' "$label" "$default" >&2
        IFS= read -r value || return 1
        [[ -z "$value" ]] && value="$default"
        if is_number_between "$value" 0 100; then
            printf '%s' "$value"
            return 0
        fi
        printf 'Threshold must be a whole number from 0 to 100.\n' >&2
    done
}

#!/usr/bin/env bash

print_section() { printf '\n--- %s ---\n' "$1"; }
command_exists() { command -v -- "$1" >/dev/null 2>&1; }
require_command() {
    if ! command_exists "$1"; then
        printf 'Required command not available: %s\n' "$1" >&2
        log_event "Missing command: $1"
        return 1
    fi
}

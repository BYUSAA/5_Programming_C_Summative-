#!/usr/bin/env bash
# Interactive Linux System Health and Resource Monitoring Manager.
# Run as a normal user, not with sudo. Process termination is deliberately
# disabled for elevated sessions by lib/process_manager.sh.

set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd)"

# Keep runtime state inside this project by default, while allowing callers
# and tests to redirect it through environment variables.
LOG_FILE="${MONITOR_LOG_FILE:-${LOG_FILE:-$PROJECT_DIR/logs/runtime/activity.log}}"
REPORT_DIR="${MONITOR_REPORT_DIR:-$PROJECT_DIR/reports/generated}"
export LOG_FILE

# Load only a local, user-controlled configuration file. It is executable
# Bash configuration, so never point MONITOR_CONFIG at an untrusted file.
CONFIG_FILE="${MONITOR_CONFIG:-$PROJECT_DIR/config/monitor.conf}"
if [[ -f "$CONFIG_FILE" ]]; then
    if [[ ! -r "$CONFIG_FILE" ]]; then
        printf 'Configuration file is not readable: %s\n' "$CONFIG_FILE" >&2
        exit 1
    fi
    # shellcheck source=/dev/null
    source "$CONFIG_FILE"
fi

: "${CPU_THRESHOLD:=80}"
: "${MEMORY_THRESHOLD:=80}"
: "${DISK_THRESHOLD:=85}"
: "${SYSTEM_LOG_LINES:=50}"

# Source shared shell functions in dependency order.
source "$PROJECT_DIR/lib/input_validation.sh"
source "$PROJECT_DIR/lib/common.sh"
source "$PROJECT_DIR/lib/activity_logger.sh"
source "$PROJECT_DIR/lib/system_info.sh"
source "$PROJECT_DIR/lib/cpu_monitor.sh"
source "$PROJECT_DIR/lib/memory_monitor.sh"
source "$PROJECT_DIR/lib/disk_monitor.sh"
source "$PROJECT_DIR/lib/process_manager.sh"
source "$PROJECT_DIR/lib/report_generator.sh"
source "$PROJECT_DIR/lib/system_log_viewer.sh"

show_menu() {
    cat <<'MENU'

========== LINUX SYSTEM HEALTH MANAGER ==========
1. Display system information
2. Monitor CPU utilization
3. Monitor memory utilization
4. Monitor disk utilization
5. View and search running processes
6. Terminate a process (safety checks apply)
7. Generate a system health report
8. View activity history
9. Clear activity log
10. Inspect system logs
0. Exit
=================================================
MENU
}

main() {
    local choice

    log_event 'Application started'
    printf 'Activity log: %s\n' "$LOG_FILE"
    printf 'Default report directory: %s\n' "$REPORT_DIR"

    while true; do
        show_menu
        choice=''
        if ! read_menu_choice choice; then
            printf '\nInput closed. Exiting the monitor.\n'
            log_event 'Application input stream closed'
            break
        fi

        case "$choice" in
            1)
                display_system_info || true
                ;;
            2)
                monitor_cpu || true
                ;;
            3)
                monitor_memory || true
                ;;
            4)
                monitor_disk || true
                ;;
            5)
                view_or_search_processes || true
                ;;
            6)
                terminate_process_safely || true
                ;;
            7)
                local selected_directory
                if selected_directory="$(read_report_directory "$REPORT_DIR")"; then
                    generate_health_report "$selected_directory" || true
                else
                    printf 'Report generation cancelled because the directory is unavailable.\n'
                    log_event 'Report generation cancelled: report directory unavailable'
                fi
                ;;
            8)
                view_activity_log "$LOG_FILE" || true
                ;;
            9)
                clear_activity_log "$LOG_FILE" || true
                ;;
            10)
                view_system_logs || true
                ;;
            0)
                printf 'Goodbye.\n'
                log_event 'Application exited by user'
                break
                ;;
            *)
                printf 'Invalid menu option. Choose one of the listed options.\n'
                log_event "Invalid menu selection: $choice"
                ;;
        esac
    done
}

main "$@"

#!/usr/bin/env bash
# Interactive Linux system health and resource manager.
set -Eeuo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd)"
LIB_DIR="$PROJECT_DIR/lib"
CONFIG_FILE="${MONITOR_CONFIG:-$PROJECT_DIR/config/monitor.conf}"
LOG_FILE="${MONITOR_LOG_FILE:-$PROJECT_DIR/logs/runtime/activity.log}"
REPORT_DIR="${MONITOR_REPORT_DIR:-$PROJECT_DIR/reports/generated}"

mkdir -p -- "$(dirname -- "$LOG_FILE")" "$REPORT_DIR"

# The example config is documentation only. Runtime config is optional and trusted local input.
if [[ -f "$CONFIG_FILE" ]]; then
    # shellcheck source=/dev/null
    source "$CONFIG_FILE"
fi
: "${CPU_THRESHOLD:=80}"
: "${MEMORY_THRESHOLD:=80}"
: "${DISK_THRESHOLD:=85}"

for module in common system_info cpu_monitor memory_monitor disk_monitor process_manager report_generator activity_logger input_validation system_log_viewer; do
    # shellcheck source=/dev/null
    source "$LIB_DIR/$module.sh"
done

log_event "Application started"

show_menu() {
    cat <<'MENU'

===== LINUX SYSTEM HEALTH MANAGER =====
1. Display system information
2. Monitor CPU utilization
3. Monitor memory utilization
4. Monitor disk utilization
5. View and search running processes
6. Terminate a process (with safety checks)
7. Generate a system health report
8. View activity history
9. Clear activity log
10. Inspect system logs
0. Exit
MENU
}

main() {
    local choice selected_report_dir
    while true; do
        show_menu
        if ! read_menu_choice choice; then
            printf '\nInput closed. Exiting.\n'
            log_event "Application ended: input closed"
            return 0
        fi
        case "$choice" in
            1) display_system_info ;;
            2) monitor_cpu ;;
            3) monitor_memory ;;
            4) monitor_disk ;;
            5) view_or_search_processes ;;
            6) terminate_process_safely ;;
            7)
                if selected_report_dir="$(read_report_directory "$REPORT_DIR")"; then
                    generate_health_report "$selected_report_dir"
                else
                    printf 'Report generation cancelled because the destination is unavailable.\n' >&2
                    log_event 'Report generation cancelled: invalid destination directory'
                fi
                ;;
            8) view_activity_log "$LOG_FILE" ;;
            9) clear_activity_log "$LOG_FILE" ;;
            10) view_system_logs ;;
            0) log_event "Application exited by user"; printf 'Goodbye.\n'; return 0 ;;
            *) printf 'Invalid menu choice. Select an option from 0 to 10.\n' ;;
        esac
        printf '\n'
    done
}

if [[ "${BASH_SOURCE[0]}" == "$0" ]]; then
    main "$@"
fi

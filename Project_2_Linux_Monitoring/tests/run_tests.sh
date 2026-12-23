#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)"
PROJECT="$ROOT/Project_2_Linux_Monitoring"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
export MONITOR_LOG_FILE="$TMP/activity.log"
export LOG_FILE="$MONITOR_LOG_FILE"
export MONITOR_REPORT_DIR="$TMP/reports"
source "$PROJECT/lib/input_validation.sh"
source "$PROJECT/lib/common.sh"
source "$PROJECT/lib/activity_logger.sh"
source "$PROJECT/lib/process_manager.sh"
source "$PROJECT/lib/system_info.sh"
source "$PROJECT/lib/cpu_monitor.sh"
source "$PROJECT/lib/memory_monitor.sh"
source "$PROJECT/lib/disk_monitor.sh"
source "$PROJECT/lib/report_generator.sh"
source "$PROJECT/lib/system_log_viewer.sh"

pass() { printf 'PASS: %s\n' "$1"; }
fail() { printf 'FAIL: %s\n' "$1" >&2; exit 1; }

bash -n "$PROJECT/scripts/system_monitor.sh"
for file in "$PROJECT"/lib/*.sh; do bash -n "$file"; done
pass 'Bash syntax for application and libraries'

is_number_between 80 0 100 && is_number_between 08 0 100 && is_number_between 0008 0 100 &&
    ! is_number_between 101 0 100 && ! is_number_between abc 0 100 &&
    ! is_number_between 999999999999999999999 0 100 || fail 'threshold validation'
[[ "$(printf '08\n' | read_threshold TEST 80)" == "8" ]] || fail 'leading-zero decimal threshold normalization'
pass 'threshold validation, decimal leading-zero handling and overflow rejection'

log_event 'test event'
grep -q 'test event' "$MONITOR_LOG_FILE" || fail 'activity logger writes events'
pass 'activity logger'

is_protected_pid 1 || fail 'PID 1 must be protected'
is_protected_pid 0 || fail 'PID 0 must be protected'
is_protected_pid "$$" || fail 'current shell must be protected'
is_protected_pid 0001 || fail 'leading-zero protected PID handling'
! is_protected_pid 99999999 || fail 'ordinary positive PID should not be inherently protected'
pass 'process termination protected-PID checks'

printf 'YES\n' | (clear_activity_log "$MONITOR_LOG_FILE" >/dev/null) || fail 'clear log operation'
[[ -s "$MONITOR_LOG_FILE" ]] || fail 'clear log should itself be logged'
pass 'confirmed log clearing and audit event'

# Verify an explicit user-selected log file can be inspected without root access.
printf 'kernel: sample boot message\nnetwork: interface ready\n' > "$TMP/system.log"
system_output="$(SYSTEM_LOG_FILE="$TMP/system.log" SYSTEM_LOG_LINES=2 view_system_logs)"
grep -q 'kernel: sample boot message' <<<"$system_output" || fail 'system log file inspection'
pass 'system log inspection from an explicit readable file'

# Exercise the read-only system monitors against the current Linux host.
display_system_info > "$TMP/system-info.txt"
grep -q 'Hostname:' "$TMP/system-info.txt" || fail 'system information output'
printf '100\n' | monitor_cpu > "$TMP/cpu.txt" || fail 'CPU monitor'
grep -q 'CPU utilization:' "$TMP/cpu.txt" || fail 'CPU utilization output'
printf '100\n' | monitor_memory > "$TMP/memory.txt" || fail 'memory monitor'
grep -q 'Total:' "$TMP/memory.txt" || fail 'memory totals output'
printf '100\n' | monitor_disk > "$TMP/disk.txt" || fail 'disk monitor'
grep -q 'Filesystem' "$TMP/disk.txt" || fail 'disk table output'
generate_health_report "$TMP/reports" > "$TMP/report-generation.txt"
report_path="$(awk -F': ' '/Report generated:/ {print $2}' "$TMP/report-generation.txt")"
[[ -s "$report_path" ]] || fail 'health report generation'
grep -q '\[MEMORY\]' "$report_path" || fail 'health report memory section'

selected_dir="$TMP/user-selected-reports"
selected_result="$(printf '%s\n' "$selected_dir" | read_report_directory "$TMP/default-reports")"
[[ "$selected_result" == "$selected_dir" ]] || fail 'user-selected report directory'
generate_health_report "$selected_result" > "$TMP/selected-report.txt"
grep -q 'Report generated:' "$TMP/selected-report.txt" || fail 'report from user-selected directory'
[[ -n "$(find "$selected_dir" -maxdepth 1 -name 'system_health_*.txt' -print -quit)" ]] || fail 'selected report file exists'
generate_health_report "$selected_dir" > "$TMP/selected-report-second.txt"
selected_report_count="$(find "$selected_dir" -maxdepth 1 -name 'system_health_*.txt' -type f | wc -l)"
(( selected_report_count == 2 )) || fail 'same-second report generation must not overwrite the first report'

# Verify that process termination blocks PID 1 before any signal is sent.
if (( EUID == 0 )); then
    if printf '1\n' | terminate_process_safely > "$TMP/protected-process.txt" 2>&1; then
        fail 'root-mode process termination should be rejected'
    fi
    grep -q 'running as root' "$TMP/protected-process.txt" || fail 'root-mode termination warning'
else
    if printf '1\n' | terminate_process_safely > "$TMP/protected-process.txt" 2>&1; then
        fail 'protected PID termination should be rejected'
    fi
    grep -q 'protected process' "$TMP/protected-process.txt" || fail 'protected PID warning'
fi
pass 'system, CPU, memory, disk, logs, report directory selection and process-safety checks'

# Smoke-test the actual interactive entry point, including clean menu exit and system-log menu.
printf '10\n0\n' | SYSTEM_LOG_FILE="$TMP/system.log" MONITOR_LOG_FILE="$TMP/menu.log" \
    MONITOR_REPORT_DIR="$TMP/menu-reports" bash "$PROJECT/scripts/system_monitor.sh" >"$TMP/menu.txt"
grep -q 'LINUX SYSTEM HEALTH MANAGER' "$TMP/menu.txt" || fail 'interactive menu display'
grep -q 'Inspect system logs' "$TMP/menu.txt" || fail 'system log menu option'
grep -q 'kernel: sample boot message' "$TMP/menu.txt" || fail 'system log menu operation'
grep -q 'Goodbye.' "$TMP/menu.txt" || fail 'interactive menu exit'
grep -q 'Application exited by user' "$TMP/menu.log" || fail 'interactive exit activity log'
pass 'interactive menu startup, system log inspection and graceful exit'

printf 'All Linux monitoring tests passed.\n'

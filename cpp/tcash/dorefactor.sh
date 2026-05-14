#!/bin/bash
# Usage: 
#   ./refactor.sh old_name new_name path
#   OR
#   ./refactor.sh          # will run all hardcoded refactors
# find·.·-type·f·-name·"*.txt"·-exec·sed·-i·'s/net8.0/net9.0/gI'·{}·+

set -e

# Function to perform the refactor
do_refactor() {
    local OLD="$1"
    local NEW="$2"
    local DIR="$3"

    if [ ! -d "$DIR" ]; then
        echo "Directory '$DIR' does not exist, skipping."
        return
    fi

    find "$DIR" -type f \( -name "*.cpp" -o -name "*.hpp" \) -exec sed -i "s/\b$OLD\b/$NEW/g" {} +
    echo "Refactored '$OLD' -> '$NEW' under $DIR"
}

# Hardcoded list of refactors: OLD NEW PATH
# Add as many as you want
DEFAULT_SRC_DIR="./src"
refactors=(
    "critical Critical ${DEFAULT_SRC_DIR}"
    "critical_wf CriticalWf ${DEFAULT_SRC_DIR}"
    "debug Debug ${DEFAULT_SRC_DIR}"
    "debug_wf DebugWf ${DEFAULT_SRC_DIR}"
    "error Error ${DEFAULT_SRC_DIR}"
    "error_wf ErrorWf ${DEFAULT_SRC_DIR}"
    "info Info ${DEFAULT_SRC_DIR}"
    "info_wf InfoWf ${DEFAULT_SRC_DIR}"
    "trace Trace ${DEFAULT_SRC_DIR}"
    "trace_wf TraceWf ${DEFAULT_SRC_DIR}"
    "warn Warn ${DEFAULT_SRC_DIR}"
    "warn_wf WarnWf ${DEFAULT_SRC_DIR}"
    "set_log_title SetLogTitle ${DEFAULT_SRC_DIR}"
    "set_spdlog_level SetSpdlogLevel ${DEFAULT_SRC_DIR}"
    "get_spdlog_level spdlog_level ${DEFAULT_SRC_DIR}"
    "get_log_path log_path ${DEFAULT_SRC_DIR}"
    "get_log_file_path log_file_path ${DEFAULT_SRC_DIR}"
    "get_log_title log_title ${DEFAULT_SRC_DIR}"
    "get_log_file log_file ${DEFAULT_SRC_DIR}"
    "get_time time ${DEFAULT_SRC_DIR}"
    "get_log_type log_type ${DEFAULT_SRC_DIR}"
)

# If 3 args provided, just do one refactor
if [ "$#" -eq 3 ]; then
    do_refactor "$1" "$2" "$3"
# If no args, run the hardcoded list
elif [ "$#" -eq 0 ]; then
    for entry in "${refactors[@]}"; do
        # split entry into parts
        OLD=$(echo "$entry" | awk '{print $1}')
        NEW=$(echo "$entry" | awk '{print $2}')
        DIR=$(echo "$entry" | awk '{print $3}')

        do_refactor "$OLD" "$NEW" "$DIR"
    done
else
    echo "Usage: $0 <old> <new> <path>   or just run $0 to use the hardcoded list"
    exit 1
fi

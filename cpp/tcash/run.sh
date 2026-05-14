#!/bin/bash

# Oneliner from script folder
set -e  # Exit on error

# --- Arg modifiable ---
BUILD_TYPE="Release"
EXECUTE_APP=0
CLEANUP=0
EXEC_VALGRIND=0
PERFORM_BUILD=0
EXEC_GDB=0
ERROR_CHECK=0
C_STD="20" # Use current max

# --- Hardcoded ---
EXEC_NAME="tcash"
PROJ_ROOT_DIR="${PWD}/."
SRC_DIR="${PROJ_ROOT_DIR}/src"
BUILD_DIR="${PROJ_ROOT_DIR}/build"
EXEC_BUILD_PATH="${BUILD_DIR}/${EXEC_NAME}"
BIN_DIR="${PROJ_ROOT_DIR}/bin/${BUILD_TYPE}"
EXEC_BIN_FILE_PATH="${BIN_DIR}/${EXEC_NAME}"

INCLUDES=(
    # isystem so it doesn't include errors from those headers too
    "-I$PROJ_ROOT_DIR/src" 
    "-I$PROJ_ROOT_DIR/src/helper"
    "-I$PROJ_ROOT_DIR/src/parts"
    "-I$PROJ_ROOT_DIR/src/ncurses"
    "-isystem$HOME/libs/spdlog/include"
    "-isystem$HOME/libs/pugixml/src"
)

COMMON_FLAGS=(
    -std=c++"${C_STD}" -Wall -Wextra -Werror -pedantic 
    -Wconversion -Wsign-conversion -Wshadow -Wnull-dereference
    -Wold-style-cast -Woverloaded-virtual -Wdouble-promotion
    -Wformat=2 -Wimplicit-fallthrough -Wswitch-enum -Wuninitialized
    -Winvalid-pch
)

error() {
    set +e # Allow errors

    echo -e "\n\033[1;34m
        ##################################
        ########## CLANG CHECK ###########
        ##################################
    \033[0m\n"
    find "${SRC_DIR}" \
        \( -type d \( -name build -o -name CMakeFiles \) -prune \) -o \
        \( -name '*.cpp' \) -print | while read -r file; do
            clang++ -fsyntax-only -Xclang -analyzer-output=html \
            "${COMMON_FLAGS[@]}" "${INCLUDES[@]}" "$file" || true
    done

    echo -e "\n\033[1;34m
        ##################################
        ########### GCC CHECK ############
        ##################################
    \033[0m\n"
    find "${SRC_DIR}" \
        \( -type d \( -name build -o -name CMakeFiles \) -prune \) -o \
        \( -name '*.cpp' \) -print | while read -r file; do
            g++ -fsyntax-only "${COMMON_FLAGS[@]}" "${INCLUDES[@]}" "$file"
    done

}

usage() {
    echo "::Usage: $0 [-b|-c|-d|-e|-h|-p|-q|-r|-v]"
    echo "    -b   Run debug version with gdb"
    echo "    -c   Cleanup build/bin directories"
    echo "    -d   Build Debug version"
    echo "    -e   Execute built binary"
    echo "    -h   Show help"
    echo "    -k   Cppcheck"
    echo "    -p   Show errors, pass in C++ version"
    echo "    -r   Build Release version"
    echo "    -v   Run Valgrind"
}

cleanup() {
    echo "::Cleaning Build Directory: ${BUILD_TYPE}"
    rm -rf "$BUILD_DIR"
    rm -rf "$BIN_DIR"
}

build() {
    echo "::Building ${BUILD_TYPE} binary"
    mkdir -p "$BUILD_DIR" "$BIN_DIR"
    cmake -S "$PROJ_ROOT_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=${BUILD_TYPE}
    make -C "$BUILD_DIR" -j"$(nproc)"
    cp "$EXEC_BUILD_PATH" "$EXEC_BIN_FILE_PATH"
    rm "$EXEC_BUILD_PATH"
    echo "::${BUILD_TYPE} build complete."
}

execute() {
    echo "::Executing App..."
    if [ -f "$EXEC_BIN_FILE_PATH" ]; then
        echo "::Running ${BUILD_TYPE} binary..."
        "$EXEC_BIN_FILE_PATH"
    else
        echo "::Error: Binary does not exist ${EXEC_BIN_FILE_PATH}"
        exit 1
    fi
}

debug() {
    echo "::Debugging App..."
    # Force the path to Debug specifically, regardless of current $BUILD_TYPE
    local DEBUG_EXEC="${PROJ_ROOT_DIR}/bin/Debug/${EXEC_NAME}"
    
    if [[ -x "$DEBUG_EXEC" ]]; then
        echo "::Debugging $DEBUG_EXEC with gdb..."
        gdb "$DEBUG_EXEC"
    else
        echo "::Error: Debug binary not found at $DEBUG_EXEC"
        exit 1
    fi
    # Process living tcash apps causing issues. then kill if necessary
    ps aux | grep tcash | grep -v grep | awk '{print $2, $11}' | while read pid cmd; do
        read -p "Kill process $pid ($cmd)? [y/N] " yn
        case $yn in
            [Yy]* ) kill -9 $pid && echo "Killed $pid";;
            * ) echo "Skipped $pid";;
        esac
    done
}

run_valgrind() {
    if [[ -x "$EXEC_BIN_FILE_PATH" ]]; then
        echo "::Running $EXEC_NAME with valgrind..."
        valgrind -s \
                 --leak-check=full \
                 --track-origins=yes \
                 --show-leak-kinds=all \
                 "$EXEC_BIN_FILE_PATH"
    else
        echo "::Error: Binary not found at ${EXEC_BIN_FILE_PATH}"
        exit 1
    fi
}

tests() {
    # todo; update to dynamically compile and run all tests in here. i'm just
    # writing each individually for now
    
    echo "Running: curses"
   
    echo "Running: xml"

}

cppck() {
    cppcheck src/
}

# Last flag wins so if you add multiple it takes that one
while getopts "bcdehkp:rv" opt; do
    case $opt in
        b) EXEC_GDB=1 ;;
        c) CLEANUP=1 ;;
        d) BUILD_TYPE="Debug"; PERFORM_BUILD=1 ;;
        e) EXECUTE_APP=1 ;;
        h) usage; exit 0 ;;
        k) cppck; exit 0 ;;
        p) C_STD="$OPTARG"; ERROR_CHECK=1 ;;
        r) BUILD_TYPE="Release"; PERFORM_BUILD=1 ;;
        v) EXEC_VALGRIND=1 ;;
        *) usage; exit 1 ;;
    esac
done

# --- Vars after arg set ---
BIN_DIR="${PROJ_ROOT_DIR}/bin/${BUILD_TYPE}"
EXEC_BIN_FILE_PATH="${BIN_DIR}/${EXEC_NAME}"

if [[ $ERROR_CHECK == 1 ]]; then
    clear;
    error
fi

if [[ $EXEC_VALGRIND == 1 ]]; then
    clear;
    run_valgrind
fi

if [[ $CLEANUP == 1 ]]; then
    clear;
    cleanup
fi

if [[ $PERFORM_BUILD == 1 ]]; then
    clear;
    build
fi

if [[ $EXEC_GDB == 1 ]]; then
    clear;
    debug
fi

if [[ $EXECUTE_APP == 1 ]]; then
    clear;
    execute
fi


# --- Examples ---
# ./build.sh -cdb
# - clean/remove execs, build debug exec, execute app with gdb
# ./build.sh -re
# - build release version, run executable
# ./build.sh -cde
# - clean/remove execs, build debug exec, execute app with gdb


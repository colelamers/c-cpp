cmake_minimum_required(VERSION 3.14.5)

project(tcash
    VERSION 0.1
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Compiled Library Binaries
set(spdlog_DIR "/home/soren/libs/spdlog/build")
set(pugixml_DIR "/home/soren/libs/pugixml/build")
set(mINI_DIR "/home/soren/libs/mINI/src/mini")
set(SQLite3_DIR "/home/soren/libs/sqlite/build")

# Only works if it can find the appropriate CMAKELists.txt file in the above
# set path.
find_package(spdlog REQUIRED)
find_package(pugixml REQUIRED)

### Dynamic libraries installed on OS
find_package(Curses REQUIRED)
# spdlog dependency
find_package(Threads REQUIRED)

add_executable(tcash ${SRC_FILES})
target_link_libraries(tcash PRIVATE)

# Implementations; .c, .cpp
target_sources(tcash PRIVATE
    src/main.cpp
    src/helper/xml.cpp
    src/account.cpp
    src/menu.cpp
    src/window.cpp
    src/helper/app_path.cpp
    src/helper/log.cpp
    src/edit_account.cpp
)

# Declarations; .h, .hpp
target_include_directories(tcash 
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/parts
        ${PROJECT_SOURCE_DIR}/src/helper
        ${PROJECT_SOURCE_DIR}/src/ncurses
        ${PROJECT_SOURCE_DIR}/src
        /home/soren/libs/sqlite/build
)

# Dynamic linking; .so
link_directories(${PROJECT_SOURCE_DIR}/libs)

# Static linking; .a
target_link_libraries(tcash PRIVATE
    Threads::Threads
    spdlog::spdlog
    pugixml::pugixml
    ${CURSES_LIBRARIES}
    /home/soren/libs/sqlite/build/libsqlite3.a
)

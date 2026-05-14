# NOTE: to make this work relative to the run.sh script, revise these to be
# relative to the root, then call this test script directly from the run.sh
# script instead.
clear;
rm sqlite_test test.db
g++ -std=c++20 -g -Wall -Wextra \
-I./src/helper \
-I/home/soren/libs/sqlite/build \
-I/home/soren/libs/spdlog/include \
-I/home/soren/libs/pugixml/include \
-I/usr/include/ncurses \
sql.cpp \
/home/soren/libs/sqlite/build/libsqlite3.a \
-lpthread -lncurses \
-o sqlite_test;
./sqlite_test;
#rm sqlite_test test.db

: '
    g++ -std=c++"${C_STD}" -g -O0 -Wall -Wextra -pthread \
        -I/home/soren/libs/pugixml/src \
        src/helper/app_path.cpp \
        src/helper/strex.cpp \
        src/helper/xml.cpp \
        tests/xml.cpp \
        /home/soren/libs/pugixml/build/libpugixml.a \
        -o ./bin/Test/test && ./bin/Test/test

    echo "Running: init"
    g++ -std=c++"${C_STD}" -g -O0 -Wall -Wextra -pthread \
        src/helper/uuid.cpp \
        src/helper/strex.cpp \
        src/helper/app_path.cpp \
        tests/init.cpp \
        -o ./bin/Test/test && ./bin/Test/test

    echo "Running: log"
    g++ -std=c++"${C_STD}" -g -O0 -Wall -Wextra -pthread \
        -I/home/soren/libs/spdlog/include \
        src/helper/log.cpp \
        src/helper/app_path.cpp \
        tests/log.cpp \
        -o ./bin/Test/test && ./bin/Test/test
'

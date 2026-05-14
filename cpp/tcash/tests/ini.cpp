#ifndef DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include <iostream>
#include <cstdint>
#include <sstream>
#include <filesystem>
#include "../src/helper/log.hpp"

TEST_CASE("Logger initializes") {
    CHECK_NOTHROW(helper::log::instance());
}

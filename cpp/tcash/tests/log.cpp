#ifndef DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../src/helper/log.hpp"

#include <iostream>
#include <cstdint>
#include <sstream>
#include <filesystem>

TEST_CASE("Logger initializes") {
    CHECK_NOTHROW(helper::log::instance());
}

TEST_CASE("Console logging does not throw") {
    auto& logger = helper::log::instance();
    CHECK_NOTHROW(logger.info("hello console"));
    CHECK_NOTHROW(logger.debug("debug message"));
    CHECK_NOTHROW(logger.trace("trace message"));
}

TEST_CASE("File logging creates log file") {
    auto& logger = helper::log::instance();

    logger.set_log_title("test_file_logging");
    CHECK_NOTHROW(logger.info_wf("hello file"));

    const auto path = logger.get_log_file("test_file_logging");
    CHECK(std::filesystem::exists(path));

    // Cleanup
    std::filesystem::remove(logger.get_log_file("test_file_logging"));
    spdlog::drop("test_file_logging");
}

TEST_CASE("File logging writes content") {
    auto& logger = helper::log::instance();

    logger.set_log_title("test_write_content");
    logger.info_wf("hello content");

    const auto path = logger.get_log_file("test_write_content");

    std::ifstream ifs(path);
    REQUIRE(ifs.is_open());

    std::string content((std::istreambuf_iterator<char>(ifs)),
        std::istreambuf_iterator<char>());

    CHECK(content.find("hello content") != std::string::npos);

    // Cleanup
    std::filesystem::remove(logger.get_log_file("test_write_content"));
    spdlog::drop("test_write_content");
}

TEST_CASE("Switching log titles uses separate files") {
    auto& logger = helper::log::instance();

    logger.set_log_title("log_a");
    logger.info_wf("message A");

    logger.set_log_title("log_b");
    logger.info_wf("message B");

    auto path_a = logger.get_log_file("log_a");
    auto path_b = logger.get_log_file("log_b");

    CHECK(std::filesystem::exists(path_a));
    CHECK(std::filesystem::exists(path_b));
    CHECK(path_a != path_b);

    // Cleanup
    std::filesystem::remove(logger.get_log_file("log_a"));
    std::filesystem::remove(logger.get_log_file("log_b"));
    spdlog::drop("log_a");
    spdlog::drop("log_b");
}

TEST_CASE("Switching log titles uses separate files") {
    auto& logger = helper::log::instance();

    logger.set_log_title("log_a");
    logger.info_wf("message A");

    logger.set_log_title("log_b");
    logger.info_wf("message B");

    auto path_a = logger.get_log_file("log_a");
    auto path_b = logger.get_log_file("log_b");

    CHECK(std::filesystem::exists(path_a));
    CHECK(std::filesystem::exists(path_b));
    CHECK(path_a != path_b);

    // Cleanup
    std::filesystem::remove(logger.get_log_file("log_a"));
    std::filesystem::remove(logger.get_log_file("log_b"));
    spdlog::drop("log_a");
    spdlog::drop("log_b");
}
#endif

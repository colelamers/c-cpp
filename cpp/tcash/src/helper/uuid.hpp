#pragma once

#include "uuid.hpp"

#include <random>
#include <sstream>
#include <string>
#include <mutex>
#include <array>

// Note: cross platform uuid generator since 
// <uuid/uuid.h> is a POSIX only library

namespace helper::Uuid {
// get uuid: helper::Uuid{}.GetUuid().c_str()
// Thread-safe random number generation
static constexpr std::array<char, 64> b64chars{
    'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P',
    'Q','R','S','T','U','V','W','X','Y','Z',
    'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p',
    'q','r','s','t','u','v','w','x','y','z',
    '0','1','2','3','4','5','6','7','8','9','-','_'
};
static std::uniform_int_distribution<int> distribute(0, 15);
// Convert into into hex
// Basically k < 10, fetch char#, k > 9, fetch k-10 + 10
static char
HexDigit(const int& val) {
    return val < 10 ? '0' + val : 'a' + (val - 10);
}

static void
UpdateBuffer(std::uniform_int_distribution<int> &distribute,
    std::array<char, 36> &buf, std::mt19937 &gen, int &pos, int i) {
    for (int j = 0; j < i; j++) {
        buf[pos++] = HexDigit(distribute(gen));
    }
}

static std::string
GenerateUuidV4() {
    // UUID length with hyphens
    thread_local std::mt19937 gen(std::random_device{}());
    std::array<char, 36> buf;
    int pos = 0;

    UpdateBuffer(distribute, buf, gen, pos, 8);
    buf[pos++] = '-';
    UpdateBuffer(distribute, buf, gen, pos, 4);
    buf[pos++] = '-';
    buf[pos++] = '4'; // v4
    UpdateBuffer(distribute, buf, gen, pos, 3);
    buf[pos++] = '-';

    std::uniform_int_distribution<int> second_distribution(8, 11);
    buf[pos++] = HexDigit(second_distribution(gen));
    UpdateBuffer(distribute, buf, gen, pos, 3);
    buf[pos++] = '-';
    UpdateBuffer(distribute, buf, gen, pos, 12);

    return std::string(buf.data(), buf.size());
}

static std::string
GenerateShortUuid() {
    // Generate 64-bit random number
    thread_local std::mt19937_64 gen(std::random_device{}());
    uint64_t sixy_four_bit_num = gen();

    std::array<char, 16> buf;
    for (int i = 15; i >= 0; i--) {
        // 0xF, grab lower 4 bits set in the sixy_four_bit_num
        // >>=, shift lower 4 bits right (remove) and pass reset
        //      sixy_four_bit_num wit the sixy_four_bit_num that has
        //      the last four bits shifted.
        buf[i] = HexDigit(sixy_four_bit_num & 0xF);
        sixy_four_bit_num >>= 4;
    }

    // Returns a 16^16, 2^64, randomly generated hexadecimal string
    return std::string(buf.data(), buf.size());
}

static std::string
GenerateShortUuidBase64() {
    // 64-bit random number
    thread_local std::mt19937_64 gen(std::random_device{}());
    uint64_t value = gen();

    // ceil(64/6) = 11 characters
    std::array<char, 11> buf;

    // Encode 64 bits in 6-bit chunks, MSB first
    for (int i = 10; i >= 0; i--) {
        // take lowest 6 bits
        // shift right 6 bits
        buf[i] = b64chars[value & 0x3F];
        value >>= 6;
    }

    return std::string(buf.data(), buf.size());
}
/*
    // todo; i think we can get rid of this?
        std::string generate_uuid_v4_stream() {
        thread_local std::mt19937 gen(helper::rd());

        std::stringstream ss;
        ss << std::hex;

        // 8 hex digits
        for (int i = 0; i < 8; i++) {
            ss << distribute(gen);
        }

        ss << "-";

        // 4 hex digits
        for (int i = 0; i < 4; i++) {
            ss << distribute(gen);
        }

        // UUID version 4
        ss << "-4";

        // 3 hex digits
        for (int i = 0; i < 3; i++) {
            ss << distribute(gen);
        }

        ss << "-";

        // variant bits
        ss << second_distribution(gen);

        // 3 hex digits
        for (int i = 0; i < 3; i++) {
            ss << distribute(gen);
        }

        ss << "-";

        // 12 hex digits
        for (int i = 0; i < 12; i++) {
            ss << distribute(gen);
        }

        return ss.str();
    }
*/
}

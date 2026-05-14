#pragma once

#include "strex.hpp"

#include <cctype>
#include <optional>
#include <string>
#include <format>
#include <cmath>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <cstring> // memcpy

namespace helper::strex {


inline std::string
ToLower(const std::string& sv) {
    if (sv.empty()) {
        return {};
    }

    std::string out(sv);
    for (char& c : out) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return out;
}

inline std::string
ToUpper(const std::string& sv) {
    if (sv.empty()) {
        return {};
    }

    std::string out(sv);
    for (char& c : out) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return out;
}

inline std::string
ToProper(const std::string& sv) {
    if (sv.empty()) {
        return {};
    }

    std::string out(sv);
    out[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[0])));

    for (std::size_t i = 1; i < out.size(); ++i) {
        out[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(out[i])));
    }

    return out;
}

inline int64_t
ToCents(const std::string& str) {
    return static_cast<int64_t>(std::llround(std::stod(str) * 100.0));
}

inline std::string
ConvertDecimalToMoney(int64_t cents) {
    bool negative = cents < 0;
    int64_t absolute_cents = std::abs(cents);

    int64_t dollars = absolute_cents / 100;
    int64_t remainder = absolute_cents % 100;

    // Use std::format (C++20) for easy padding of the cents
    return std::format("{}{}.{:02d}", negative ? "-" : "", dollars, remainder);
}

inline int64_t
ConvertMoneyToDecimal(const std::string& str) {
    if (str.empty()) {
        return 0;
    }

    std::string s(str);
    size_t dot_pos = s.find('.');

    // No decimal point; ex: 123
    if (dot_pos == std::string::npos) {
        // todo; so this is kind of a bug. if we * 100, we get the decimal points,
        // however it tacks them on every time so additive 00's, which multiplies the
        // value by 100 each time. removing it assumes there are always decimals.
        // it's "ok", but a good qol would be to assume no decimal, it's all ones,
        // and if decimals found, then track them. but this fixes the main issue.
        return std::stoll(s);
    }

    // Tenths decimal point; ex: 123.4
    std::string dollars_part = s.substr(0, dot_pos);
    std::string cents_part = s.substr(dot_pos + 1);

    // Normalize cents to exactly 2 digits
    if (cents_part.length() > 2) {
        // Truncate "123.456" -> "45"
        // todo; could fix to round?
        cents_part = cents_part.substr(0, 2);
    } else {
        // Pad 123.4 to have trailing 0s
        while (cents_part.length() < 2) {
            cents_part += '0';
        }
    }

    int64_t dollars = std::stoll(dollars_part.empty() ? "0" : dollars_part);
    int64_t cents = std::stoll(cents_part);

    // Combine them
    return (dollars * 100) + cents;
}


inline std::string
GetMoneyFromDecimal(const std::string& str) {
    // Basically takes std::string ex(12345) and converts it to 12345.00
    // from the string. It gives us a wrapper to properly parse a string
    // into the int64_t value, but then also to return it back as a string
    // in the proper format.
    return ConvertDecimalToMoney(ConvertMoneyToDecimal(str));
}

inline std::optional<int>
ToInt(const std::string& str) {
    try {
        size_t pos;
        int v = std::stoi(str, &pos);
        if (pos == str.size())
            return v;
    } catch (...) {}
    return std::nullopt;
}

inline std::optional<double>
ToDouble(const std::string& str) {
    try {
        size_t pos;
        double v = std::stod(str, &pos);
        if (pos == str.size())
            return v;
    } catch (...) {}
    return std::nullopt;
}

inline std::optional<float>
ToFloat(const std::string& str) {
    try {
        size_t pos;
        float v = std::stof(str, &pos);
        if (pos == str.size())
            return v;
    } catch (...) {}
    return std::nullopt;
}

inline std::chrono::system_clock::time_point
ParseToChrono(
    const std::string& date_str, const std::string& format) {
    using namespace std::chrono;
    std::tm t = {};
    std::istringstream ss(date_str);

    ss >> std::get_time(&t, format.c_str());

    if (ss.fail()) {
        return system_clock::time_point::min();
    }

    // mktime converts local tm to time_t
    std::time_t tt = std::mktime(&t);
    return system_clock::from_time_t(tt);
}

inline std::string
GetYMD(const std::string& date_str) {
    using namespace std::chrono;
    system_clock::time_point tp = ParseToChrono(date_str, "%Y%m%d");
    if (tp == system_clock::time_point::min()) {
        return "INVALID DATE";
    }
    return std::format("{:%Y%m%d}",
        std::chrono::zoned_time{std::chrono::current_zone(), tp});
}

inline std::string
GetMDY(const std::string& date_str) {
    using namespace std::chrono;
    system_clock::time_point tp = ParseToChrono(date_str, "%m%d%Y");
    if (tp == system_clock::time_point::min()) {
        return "INVALID DATE";
    }
    return std::format("{:%m%d%Y}",
        std::chrono::zoned_time{std::chrono::current_zone(), tp});
}

inline std::string
GetDMY(const std::string& date_str) {
    using namespace std::chrono;
    system_clock::time_point tp = ParseToChrono(date_str, "%d%m%Y");
    if (tp == system_clock::time_point::min()) {
        return "INVALID DATE";
    }
    return std::format("{:%d%m%Y}",
        std::chrono::zoned_time{std::chrono::current_zone(), tp});
}

inline std::string
GetYMDHMSE(const std::string& date_str) {
    using namespace std::chrono;
    system_clock::time_point tp = ParseToChrono(date_str,
        "%Y-%m-%d %H:%M:%S");
    if (tp == system_clock::time_point::min()) {
        return "INVALID DATE";
    }
    return std::format("{:%Y-%m-%d %H:%M:%S}",
        std::chrono::zoned_time{current_zone(), tp});
}

inline std::string
GetFullUTC(const std::string& date_str) {
    using namespace std::chrono;
    system_clock::time_point tp = ParseToChrono(date_str, "%Y-%m-%d %H:%M:%S");
    if (tp == system_clock::time_point::min()) {
        return "INVALID DATE";
    }
    return std::format("{:%Y-%m-%d %H:%M:%S} UTC",
        std::chrono::zoned_time{"UTC", tp});
}
}

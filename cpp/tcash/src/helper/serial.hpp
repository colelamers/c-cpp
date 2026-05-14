#pragma once

#include <string>
#include <vector>
#include <memory>
#include <bit>
#include <array>

namespace helper::serial {

// Main TEMPLATES, all others must match this generic
template<typename T>
std::vector<uint8_t>
Serialize(const T& val);

template<typename T>
T
Deserialize(const std::vector<uint8_t>& serialized_datum);

template<>
std::vector<uint8_t> inline
Serialize<int64_t>(const int64_t& val) {
    std::array<uint8_t, sizeof(int64_t)> bytes =
        std::bit_cast<std::array<uint8_t, sizeof(int64_t)>>(val);
    return { bytes.begin(), bytes.end() };
}

template<>
std::vector<uint8_t> inline
Serialize<double>(const double& val) {
    // this initializes the list to have 1 item with the number 8
    // std::vector<uint8_t> buf{8}; that is why you need parenthesis
    std::vector<uint8_t> buf(8);
    std::memcpy(buf.data(), &val, sizeof(double));
    return buf;
}

template<>
std::vector<uint8_t> inline
Serialize<std::string>(const std::string& s) {
    return std::vector<uint8_t>(s.begin(), s.end());
}

template<>
int64_t inline
Deserialize<int64_t>(const std::vector<uint8_t>& v) {
    if (v.size() != sizeof(int64_t)) {
        return -1;
    }
    std::array<uint8_t, sizeof(int64_t)> bytes;
    std::copy(v.begin(), v.end(), bytes.begin());
    return std::bit_cast<int64_t>(bytes);
}

template<>
double inline
Deserialize<double>(const std::vector<uint8_t>& serialized_double) {
    double val;
    std::memcpy(&val, serialized_double.data(), sizeof(double));
    return val;
}

template<>
std::string inline
Deserialize<std::string>(const std::vector<uint8_t>& serialized_string) {
    return std::string(serialized_string.begin(), serialized_string.end());
}
}

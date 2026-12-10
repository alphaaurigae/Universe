#ifndef UNICODE_RANGE_H
#define UNICODE_RANGE_H

#include <unicode/unistr.h>
#include <unicode/ustream.h>

#include <bitset>
#include <charconv>
#include <cstdint>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "delimiters.h"
#include "format_unicode_char.h"
#include "print_flags.h"

inline constexpr int32_t kMaxUnicodeCodePoint = 0x10FFFF;
inline constexpr int32_t kSurrogateLow = 0xD800;
inline constexpr int32_t kSurrogateHigh = 0xDFFF;

inline bool isHex(std::string_view input) noexcept {
    return input.size() >= 2 && input[0] == '0' && (input[1] == 'x' || input[1] == 'X');
}

inline bool isValidCodePoint(int32_t code_point) noexcept {
    return code_point >= 0 && code_point <= kMaxUnicodeCodePoint &&
           (code_point < kSurrogateLow || code_point > kSurrogateHigh);
}

inline int32_t parseUtf8ByteSequence(std::string_view token) {
    std::string bytes;
    std::size_t pos = 0;

    while (pos < token.size()) {
        const std::size_t slash = token.find('/', pos);
        const std::string_view byte_token = token.substr(pos, slash == std::string_view::npos ? std::string_view::npos : slash - pos);

        if (!isHex(byte_token)) {
            throw std::invalid_argument("invalid UTF-8 byte token (expected 0xNN): " + std::string(byte_token));
        }

        const std::string_view digits = byte_token.substr(2);
        uint32_t byte_value = 0;
        const auto [ptr, ec] = std::from_chars(digits.data(), digits.data() + digits.size(), byte_value, 16);

        if (ec != std::errc{} || ptr != digits.data() + digits.size() || byte_value > 0xFF) {
            throw std::invalid_argument("invalid UTF-8 byte token: " + std::string(byte_token));
        }

        bytes.push_back(static_cast<char>(static_cast<unsigned char>(byte_value)));

        if (slash == std::string_view::npos) {
            break;
        }
        pos = slash + 1;
    }

    if (bytes.empty()) {
        throw std::invalid_argument("empty UTF-8 byte sequence");
    }

    const icu::UnicodeString decoded = icu::UnicodeString::fromUTF8(bytes);
    if (decoded.isBogus() || decoded.countChar32() != 1) {
        throw std::invalid_argument("UTF-8 byte sequence does not decode to exactly one code point: " + std::string(token));
    }

    return decoded.char32At(0);
}

inline int32_t parseCodePointComponent(std::string_view token) {
    if (token.empty()) {
        throw std::invalid_argument("empty code point component");
    }

    if (token.find('/') != std::string_view::npos) {
        return parseUtf8ByteSequence(token);
    }

    const bool hex = isHex(token);
    const std::string_view digits = hex ? token.substr(2) : token;

    if (digits.empty()) {
        throw std::invalid_argument("missing digits after '0x' prefix: " + std::string(token));
    }

    int32_t value = 0;
    const auto [ptr, ec] = std::from_chars(digits.data(), digits.data() + digits.size(), value, hex ? 16 : 10);

    if (ec != std::errc{} || ptr != digits.data() + digits.size()) {
        throw std::invalid_argument("invalid numeric value: " + std::string(token));
    }

    return value;
}

inline void printUnicodeRange(const std::vector<std::string>& ranges, const std::bitset<8>& print_flags, std::string& output, const Delimiters& delimiters) {
    output.clear();

    for (const auto& range : ranges) {
        std::vector<std::string> subranges;
        std::istringstream iss(range);
        std::string subrange;

        while (std::getline(iss, subrange, ',')) {
            subranges.push_back(subrange);
        }

        for (const auto& sr : subranges) {
            const std::size_t dash = sr.find('-');
            const std::string_view start_token = dash == std::string::npos ? std::string_view(sr) : std::string_view(sr).substr(0, dash);
            const std::string_view end_token = dash == std::string::npos ? start_token : std::string_view(sr).substr(dash + 1);

            const int32_t start_num = parseCodePointComponent(start_token);
            const int32_t end_num = parseCodePointComponent(end_token);

            if (start_num > end_num) {
                throw std::invalid_argument("reversed range (start > end): " + sr);
            }
            if (!isValidCodePoint(start_num) || !isValidCodePoint(end_num)) {
                throw std::invalid_argument("code point out of valid Unicode scalar range [0, 0x10FFFF] (excluding surrogates): " + sr);
            }

            for (int32_t char_num = start_num; char_num <= end_num; ++char_num) {
                if (delimiters.block) {
                    output += *delimiters.block;
                }

                formatUnicodeChar(char_num, print_flags, output, delimiters.main);

                if (delimiters.block) {
                    output += *delimiters.block;
                }

                if (print_flags.test(std::to_underlying(PrintFlag::newline))) {
                    output += '\n';
                }
            }
        }
    }
}
#endif

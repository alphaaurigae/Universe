#ifndef FORMAT_UNICODE_CHAR_H
#define FORMAT_UNICODE_CHAR_H

#include <unicode/unistr.h>
#include <unicode/ustream.h>

#include <bitset>
#include <cstdint>
#include <format>
#include <optional>
#include <string>
#include <utility>

#include "print_flags.h"

inline constexpr uint32_t kBmpMax = 0xFFFF;
inline constexpr uint32_t kSupplementaryOffset = 0x10000;
inline constexpr uint32_t kHighSurrogateBase = 0xD800;
inline constexpr uint32_t kLowSurrogateBase = 0xDC00;
inline constexpr uint32_t kLowTenBitMask = 0x3FF;

inline void appendDelimiter(std::string& output, std::optional<char> delimiter) {
    if (delimiter) {
        output += *delimiter;
    }
}

inline void formatUnicodeChar(UChar32 code_point, const std::bitset<8>& print_flags, std::string& output, std::optional<char> main_delimiter) {
    if (print_flags.test(std::to_underlying(PrintFlag::decimal))) {
        output += std::to_string(static_cast<int32_t>(code_point));
        appendDelimiter(output, main_delimiter);
    }

    if (print_flags.test(std::to_underlying(PrintFlag::utf8))) {
        const icu::UnicodeString singleChar(code_point);
        std::string utf8_str;
        singleChar.toUTF8String(utf8_str);

        bool first = true;
        for (const unsigned char byte : utf8_str) {
            if (!first) {
                output += '/';
            }
            output += std::format("0x{:02x}", byte);
            first = false;
        }
        appendDelimiter(output, main_delimiter);
    }

    if (print_flags.test(std::to_underlying(PrintFlag::utf16))) {
        const auto cp = static_cast<uint32_t>(code_point);
        if (cp > kBmpMax) {
            const uint32_t v = cp - kSupplementaryOffset;
            const auto high = static_cast<uint16_t>(kHighSurrogateBase + (v >> 10));
            const auto low = static_cast<uint16_t>(kLowSurrogateBase + (v & kLowTenBitMask));
            output += std::format("0x{:04x}/0x{:04x}", high, low);
        } else {
            output += std::format("0x{:04x}", static_cast<uint16_t>(cp));
        }
        appendDelimiter(output, main_delimiter);
    }

    if (print_flags.test(std::to_underlying(PrintFlag::utf32))) {
        output += std::format("0x{:08x}", static_cast<uint32_t>(code_point));
        appendDelimiter(output, main_delimiter);
    }

    if (print_flags.test(std::to_underlying(PrintFlag::symbol))) {
        const icu::UnicodeString singleChar(code_point);
        std::string utf8_str;
        singleChar.toUTF8String(utf8_str);
        output += utf8_str;
        appendDelimiter(output, main_delimiter);
    }
}

#endif

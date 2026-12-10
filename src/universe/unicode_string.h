#ifndef UNICODE_STRING_H
#define UNICODE_STRING_H

#include <unicode/ucnv.h>
#include <unicode/ucnv_err.h>
#include <unicode/unistr.h>
#include <unicode/ustream.h>
#include <unicode/utypes.h>

#include <bitset>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include "delimiters.h"
#include "format_unicode_char.h"
#include "print_flags.h"

inline icu::UnicodeString strictUtf8Decode(const std::string& input) {
    UErrorCode status = U_ZERO_ERROR;
    UConverter* conv = ucnv_open("UTF-8", &status);
    if (U_FAILURE(status)) {
        throw std::runtime_error("Failed to open UTF-8 converter.");
    }

    ucnv_setToUCallBack(conv, UCNV_TO_U_CALLBACK_STOP, nullptr, nullptr, nullptr, &status);
    if (U_FAILURE(status)) {
        ucnv_close(conv);
        throw std::runtime_error("Failed to configure UTF-8 converter.");
    }

    icu::UnicodeString result;
    UChar buffer[1024];
    const char* source = input.data();
    const char* const sourceLimit = input.data() + input.size();

    status = U_ZERO_ERROR;
    do {
        UChar* target = buffer;
        UChar* const targetLimit = buffer + (sizeof(buffer) / sizeof(buffer[0]));
        ucnv_toUnicode(conv, &target, targetLimit, &source, sourceLimit, nullptr, true, &status);
        result.append(buffer, static_cast<int32_t>(target - buffer));
    } while (status == U_BUFFER_OVERFLOW_ERROR);

    ucnv_close(conv);

    if (U_FAILURE(status)) {
        throw std::invalid_argument("Input contains invalid UTF-8 sequences.");
    }

    return result;
}

inline void printUnicodeString(const std::string& input, const std::bitset<8>& print_flags, std::string& output, const Delimiters& delimiters) {
    if (input.empty()) {
        return;
    }

    const icu::UnicodeString unicodeStr = strictUtf8Decode(input);

    output.clear();

    for (int32_t i = 0; i < unicodeStr.length();) {
        UChar32 ch;
        const int32_t prevIndex = i;
        U16_NEXT(unicodeStr.getBuffer(), i, unicodeStr.length(), ch);

        if (i == prevIndex) {
            throw std::runtime_error("Infinite loop detected in U16_NEXT processing.");
        }

        if (delimiters.block) {
            output += *delimiters.block;
        }

        formatUnicodeChar(ch, print_flags, output, delimiters.main);

        if (delimiters.block) {
            output += *delimiters.block;
        }

        if (print_flags.test(std::to_underlying(PrintFlag::newline))) {
            output += '\n';
        }
    }
}

#endif

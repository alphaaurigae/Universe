#include "delimiters.h"
#include "print_flags.h"
#include "unicode_range.h"

#include <bitset>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string>
#include <utility>
#include <vector>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    const std::string input(reinterpret_cast<const char*>(data), size);
    const std::vector<std::string> ranges{input};

    std::bitset<8> print_flags;
    print_flags.set(std::to_underlying(PrintFlag::decimal));
    print_flags.set(std::to_underlying(PrintFlag::utf8));
    print_flags.set(std::to_underlying(PrintFlag::utf16));
    print_flags.set(std::to_underlying(PrintFlag::utf32));
    print_flags.set(std::to_underlying(PrintFlag::symbol));

    std::string output;
    const Delimiters delimiters{',', ';'};

    try {
        printUnicodeRange(ranges, print_flags, output, delimiters);
    } catch (const std::exception&) {
    }

    return 0;
}

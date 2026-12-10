#ifndef PRINT_FLAGS_H
#define PRINT_FLAGS_H

#include <cstdint>

enum class PrintFlag : std::uint8_t {
    decimal = 0,
    utf8    = 1,
    symbol  = 2,
    newline = 3,
    utf16   = 4,
    utf32   = 5,
};

#endif

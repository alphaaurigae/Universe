#include "unicode_range.h"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <string>
#include <string_view>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    const std::string_view input(reinterpret_cast<const char*>(data), size);

    try {
        static_cast<void>(parseCodePointComponent(input));
    } catch (const std::exception&) {
    }

    return 0;
}

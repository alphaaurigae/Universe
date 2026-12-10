#include "argument_parser.h"
#include "delimiters.h"
#include "print_flags.h"
#include "unicode_range.h"
#include "unicode_string.h"

#include <bitset>
#include <exception>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main(int argc, char* argv[]) {
    std::vector<std::string> ranges;
    std::string input;
    std::bitset<8> print_flags;
    bool is_range = false;
    bool is_input = false;
    Delimiters delimiters{' ', ' '};

    parseCommandLineArgs(argc, argv, ranges, input, print_flags, is_range, is_input, delimiters);

    if (is_range && ranges.empty()) {
        std::cerr << "Error: No range provided for unicode ranges.\n";
        return 1;
    }

    if (!is_range && input.empty()) {
        std::cerr << "Error: No input string provided for unicode string.\n";
        return 1;
    }

    std::string output;

    try {
        if (is_range) {
            printUnicodeRange(ranges, print_flags, output, delimiters);
        } else {
            printUnicodeString(input, print_flags, output, delimiters);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    if (print_flags.test(std::to_underlying(PrintFlag::newline))) {
        std::cout << output;
    } else if (!output.empty()) {
        std::cout << output << ' ' << '\n';
    } else {
        std::cout << '\n';
    }

    return 0;
}

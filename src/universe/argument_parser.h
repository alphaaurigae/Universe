#ifndef ARGUMENT_PARSER_H
#define ARGUMENT_PARSER_H

#include <algorithm>
#include <array>
#include <bitset>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "delimiters.h"
#include "print_flags.h"

inline void printHelpMenu() {
    std::cout << "Usage: ./universe [OUTPUT OPTIONS] [DELIMITER OPTIONS] [INPUT]\n\n"
              << "-h, --help      Show help menu.\n\n"
              << "Output print:\n"
              << "-s, --symbol    Unicode rendered Symbol\n"
              << "-d, --dnum      Unicode decimal.\n"
              << "-x, --utf8      Unicode utf-8 hexadecimal, prefix '0x'.\n"
              << "-t, --utf16     Unicode utf-16 hexadecimal, prefix '0x'.\n"
              << "-u, --utf32     Unicode utf-32 hexadecimal, prefix '0x'.\n\n"
              << "Output format (optionally):\n"
              << "-n, --newline   Each output in a new line.\n"
              << "Delimiter options:\n"
              << " to separate main output e.g 0x101,e, \n"
              << "--main_delimiter_space   \n"
              << "--main_delimiter_none   \n"
              << "--main_delimiter_comma   \n"
              << "--main_delimiter_semicolon   \n"
              << " to separate blocks output e.g ;0x69,E,;;0x70,F,;\n"
              << "--block_delimiter_space   \n"
              << "--block_delimiter_none  \n"
              << "--block_delimiter_comma   \n"
              << "--block_delimiter_semicolon   \n"
              << "Input:\n"
              << "-r, --range | Input as base-10 decimal & base-16 hexadecimal singles and ranges\n"
              << "-ia, --input-arg   Input as a UTF-8\n\n"
              << "The input can be one or more of the following formats:\n"
              << "For -r \n"
              << "1. Single (decimal) [65]\n"
              << "2. Single (hexadecimal) [0x41] [0xe2/0x81/0xb5] [0x2074] [0x000000e2]\n"
              << "3. Range of decimal code points [60-90]\n"
              << "4. Range of hexadecimal [0x41-0x5A]\n"
              << "5. Comma-separated list of decimal code points and/or ranges [65,70-75]\n"
              << "6. Comma-separated list of hexadecimal code points and/or ranges [0x41,0x46-0x4B]\n"
              << "7. Mixed [65,0x67,70-75,0x41-0x5A]\n"
              << "Samples -r:\n"
              << "./universe -s -n -r \"60-9\"\n"
              << "./universe -s -x -n -r  \"60-90\"\n"
              << "./universe -s -x -d -n -r 60-90\n"
              << "./universe -s -x -d -n -r  \"0x41-0x5A\"\n"
              << "Ranges can be specified in the following formats:\n"
              << "Single: e.g. 65\n"
              << "Range: e.g. 0x41-0x5A\n"
              << "Comma-separated list single and range: 0x41,0x43,0x46-0x4B\n\n"
              << "Samples --ia \n"
              << "\"UTF-8 input e.g [\"input\"] \n"
              << " For -ia ALL CHARACTERS are input unless \\ escaped.\n"
              << "./universe -s -n --main_delimiter_comma --block_delimiter_semicolon -ia \"tux\""
              << "./universe -s -n -x -ia \"foo bar barr fooo 1337\"\n\n"
              << "Info:\n"
              << "Default delimiter is space!\n"
              << "For -r and -ia input as \"argument\" or 'argument' or in quotes or direct e.g -ia input\n"
              << "Exactly one of -r or -ia is required, and at least one of -s -d -x -t -u.\n";
}

inline void parseCommandLineArgs(
    int argc,
    char* argv[],
    std::vector<std::string>& ranges,
    std::string& input,
    std::bitset<8>& print_flags,
    bool& is_range,
    bool& is_input,
    Delimiters& delimiters
) {
    if (argc == 1) {
        printHelpMenu();
        exit(0);
    }

    for (int i = 1; i < argc; i++) {
        const std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            printHelpMenu();
            exit(0);
        } else if (arg == "-r" || arg == "--range") {
            is_range = true;
            i++;
            while (i < argc && argv[i][0] != '-') {
                std::string range = argv[i];
                std::replace(range.begin(), range.end(), ' ', ',');
                ranges.push_back(std::move(range));
                i++;
            }
            i--;
        } else if (arg == "-d" || arg == "--dnum") {
            print_flags.set(std::to_underlying(PrintFlag::decimal));
        } else if (arg == "-x" || arg == "--utf8") {
            print_flags.set(std::to_underlying(PrintFlag::utf8));
        } else if (arg == "-t" || arg == "--utf16") {
            print_flags.set(std::to_underlying(PrintFlag::utf16));
        } else if (arg == "-u" || arg == "--utf32") {
            print_flags.set(std::to_underlying(PrintFlag::utf32));
        } else if (arg == "-s" || arg == "--symbol") {
            print_flags.set(std::to_underlying(PrintFlag::symbol));
        } else if (arg == "-n" || arg == "--newline") {
            print_flags.set(std::to_underlying(PrintFlag::newline));
        } else if (arg == "-ia" || arg == "--input-arg") {
            is_input = true;
            i++;
            if (i < argc) {
                input = argv[i];
            } else {
                std::cerr << "Error: -ia/--input-arg requires a value.\n";
                exit(1);
            }
        } else if (arg == "--main_delimiter_space") {
            delimiters.main = ' ';
        } else if (arg == "--main_delimiter_none") {
            delimiters.main = std::nullopt;
        } else if (arg == "--main_delimiter_comma") {
            delimiters.main = ',';
        } else if (arg == "--main_delimiter_semicolon") {
            delimiters.main = ';';
        } else if (arg == "--block_delimiter_space") {
            delimiters.block = ' ';
        } else if (arg == "--block_delimiter_none") {
            delimiters.block = std::nullopt;
        } else if (arg == "--block_delimiter_comma") {
            delimiters.block = ',';
        } else if (arg == "--block_delimiter_semicolon") {
            delimiters.block = ';';
        } else {
            std::cerr << "Error: Invalid argument: " << arg << '\n';
            exit(1);
        }
    }

    if (is_range && is_input) {
        std::cerr << "Error: -r/--range and -ia/--input-arg are mutually exclusive.\n";
        exit(1);
    }

    if (!is_range && !is_input) {
        std::cerr << "Error: One of -r/--range or -ia/--input-arg is required.\n";
        exit(1);
    }

    static constexpr std::array<PrintFlag, 5> output_format_flags{
        PrintFlag::decimal, PrintFlag::utf8, PrintFlag::symbol, PrintFlag::utf16, PrintFlag::utf32
    };
    const bool has_output_format = std::ranges::any_of(output_format_flags, [&print_flags](PrintFlag flag) {
        return print_flags.test(std::to_underlying(flag));
    });
    if (!has_output_format) {
        std::cerr << "Error: At least one output format is required (-s -d -x -t -u).\n";
        exit(1);
    }
}

#endif

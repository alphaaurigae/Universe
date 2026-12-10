#ifndef DELIMITERS_H
#define DELIMITERS_H

#include <optional>

struct Delimiters {
    std::optional<char> main;
    std::optional<char> block;
};

#endif

# Universe

> String or range to rendered Unicode symbol, decimal, hexadecimal utf-8, utf-16, utf-32 [0x41] [0xe2/0x81/0xb5] [0x2074] [0x000000e2]


## Build

- Build OS: "Ubuntu 24.04"

... cmake ...
(g++/clang - Cmakelists "option(USE_CLANG" ON/OFF - default clang)

- ```./build_cmake.sh``` - 1. Tidy build && dirs build; 2. Build; 3. Unittest shunit2
- ```./clean_cmake.sh``` - Tidy build && dirs

This copy's `CMakeLists.txt` currently requires Clang >= 16 or GCC >= 13 (raised from the
previous 14/11 floor to use `std::format`); see `guidance.md` for the reasoning. This is a
template file shared across other projects, so treat the floor and sanitizer flags as owned
elsewhere rather than authoritative here.


## Deps

Test OS ubuntu 24.04
```
- libicu-dev | https://github.com/unicode-org/icu | https://icu.unicode.org/

Optional:
- shunit2 | https://github.com/kward/shunit2
```


## Usage

- See src/universe/argument_parser.h or bin/universe -h

E.g:
> Range = symbol
```
bin/universe  -s -r '60-62'
 <   =   >  
```
- See unit/shunit2test.sh ; src/universe/argument_parser.h


The ranges of Unicode numbers to print can be specified in the following formats:

- Single dec or hex: e.g. 65 [0x41] [0xe2/0x81/0xb5]
- Range of numbers: e.g. 65-90 [0x41-0x43]
- Comma-separated list of numbers and/or ranges: e.g. [65,67,70-75] [0x41,0x43,0x46-0x4B]

The `[0xe2/0x81/0xb5]` form takes literal UTF-8 bytes (as `0xNN` tokens joined by `/`) and decodes
them as a single code point; it can also be used as either end of a `-r` range, e.g.
`0xc3/0xa2-0xc3/0xa9`.

If `-ia` option is used, the input will be treated as a UTF-8 string instead of Unicode ranges,
and is strictly validated — malformed or truncated UTF-8 is rejected with an error rather than
silently substituted.

Exactly one of `-r` or `-ia` is required, and at least one output format (`-s -d -x -t -u`) must
be given.


## Resources
`https://www.unicode.org/Public/UCD/latest/ucd/`

- "left column" directory files e.g 0024 ; PR # Sc DOLLAR SIGN --> [0024] = $
```
bin/universe -s  --main_delimiter_none --block_delimiter_none -r "0x0024"
$ 
```
```
bin/universe -s   --main_delimiter_comma --block_delimiter_none -r "0x00A2-0x00A5"
¢,£,¤,¥, 
```


## JSON output

Not implemented. An earlier, unreachable, commented-out stub existed in `main.cpp` and has been
removed; see `guidance.md` for a proposed real implementation using Poco::JSON.


## Test

- `./shunit2_run.sh`, or `ctest --test-dir build` after configuring.
- 25 automated cases in `unit/shunit2test.sh`: original positive-path behaviour, validation/error
  paths, the UTF-8-byte-sequence and surrogate-pair fixes, and strict UTF-8 rejection for `-ia`.


## Fuzzing

Optional, off by default, Clang-only (libFuzzer):
```
cmake -S . -B build -DUSE_CLANG=ON -DENABLE_FUZZING=ON
cmake --build build
bin/fuzz_range_component -max_total_time=60
bin/fuzz_range -max_total_time=60
bin/fuzz_string -max_total_time=60
```
Targets `parseCodePointComponent`, `printUnicodeRange`, and `printUnicodeString` directly. See
`guidance.md` for what's already been run against them.


## Todo

- Real JSON output (Poco::JSON), see `guidance.md`.
- Split header-only logic into compiled translation units, see `guidance.md`.
- Table-driven argument parser (currently a flat if/else chain), see `guidance.md`.
- See `guidance.md` for the full list of outstanding issues and possible paths forward.

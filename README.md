# Expression converter and calculator

A C++ command-line program that converts arithmetic between infix (`3 + 4 * 2`) and postfix (`3 4 2 * +`), then works out the answer. It uses a stack built from a linked list.

![Program output](screenshot.png)

## Features

- Converts in both directions
- Supports `+ - * / ^`, brackets, decimals and negative numbers
- Explains what is wrong with a bad expression instead of crashing

## Technologies

C++17 and the standard library only. You need a C++17 compiler such as g++; there is nothing else to install.

## Build and run

```
git clone https://github.com/MOHANAD75357/cpp-expression-converter.git
cd cpp-expression-converter
g++ -std=c++17 main.cpp -o converter
g++ -std=c++17 tests.cpp -o tests
```

`tests` runs 28 checks. In postfix, separate everything with spaces. A `~` means "make this negative", so `-3 + 5` becomes `3 ~ 5 +`.

## Files

| File | What it does |
|---|---|
| `expression.h` | The stack, both conversions and the calculator |
| `main.cpp` | The menu |
| `tests.cpp` | Tests |
| `original/` | The code as I submitted it for a course in 2025 |

## What changed since the original

| Input | Original | Now |
|---|---|---|
| `-3 + 5` | Crashed | 2 |
| `( 1 + 2` | Crashed | "unmatched (" |
| `2 ^ 3 ^ 2` | 64 | 512 |
| `1 / 3 * 3` | 0.999999 | 1 |
| `1 / 0` | `inf` | "division by zero" |

I wrote the original code for coursework at Bishop's University. I made this revision with help from an AI assistant.

## Known limitations

- No variables or functions such as `sqrt`.
- Scientific notation such as `1e5` works in postfix but not in infix.
- Converting to infix adds more brackets than strictly needed.

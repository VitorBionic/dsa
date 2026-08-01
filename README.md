# Data Structures and Algorithms C Library

A lightweight and reusable Data Structures and Algorithms library written in C. It provides implementations of fundamental data structures, including linked lists, stacks, queues, sets, hash tables, trees, and others, designed to be used in larger and more complex C projects.

## Requirements

- GCC
- GNU Make
- POSIX-compatible system (Linux)

## Building

Clone the repository:

```sh
git clone https://github.com/VitorBionic/dsa.git
cd dsa
```

Build the shared (`.so`) and static (`.a`) libraries:

```sh
make
```

The generated files will be placed in:

```text
build/release/lib/
```

## Debug Build

To build the project with debug information and sanitizers enabled:

```sh
make debug
```

This enables:

- AddressSanitizer
- UndefinedBehaviorSanitizer
- Debug symbols (`-g`)
- Extra compiler warnings

## Running Tests

Build and execute all unit tests:

```sh
make test
```

## Installation

Install the library, headers and pkg-config file:

```sh
sudo make install
```

By default, the installation prefix is:

```text
/usr/local
```

To install somewhere else:

```sh
sudo make install PREFIX=/opt
```

To uninstall:

```sh
sudo make uninstall
```

## Using the Library

After installation, compile your project with:

```sh
gcc main.c $(pkg-config --cflags --libs dsa)
```

If your `pkg-config` implementation does not search `/usr/local/lib/pkgconfig` by default, add:

```sh
export PKG_CONFIG_PATH="/usr/local/lib/pkgconfig${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
```

to your shell configuration file (for example, `~/.bashrc`).

## Project Structure

```text
include/    Public headers
src/        Library source code
tests/      Unit tests
build/      Generated files
```

## License

This project is licensed under the MIT License. See the `LICENSE` file for details.

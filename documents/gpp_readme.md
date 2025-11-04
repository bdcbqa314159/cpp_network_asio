# Survival Guide: g++ (GNU C++ Compiler)

This guide covers the essentials for using `g++` to compile, debug, and optimize C++ code on Linux.

## What is g++?

- `g++` is the GNU C++ compiler, part of the GCC (GNU Compiler Collection).
- It compiles C++ source files into executables or libraries.

## Basic Compilation

```bash
g++ main.cpp -o main
```

- Compiles `main.cpp` and creates an executable named `main`.

## Compile Multiple Files

```bash
g++ file1.cpp file2.cpp -o myapp
```

## Set C++ Standard

```bash
g++ -std=c++20 main.cpp -o main
```

- Use `-std=c++11`, `-std=c++14`, `-std=c++17`, or `-std=c++20` as needed.

## Enable Warnings

```bash
g++ -Wall -Wextra main.cpp -o main
```

- `-Wall` enables most warnings.
- `-Wextra` enables even more.

## Optimization Levels

```bash
g++ -O2 main.cpp -o main
```

- `-O0` (no optimization, default)
- `-O1`, `-O2`, `-O3` (increasing optimization)
- `-Og` (optimize for debugging)

## Debugging

```bash
g++ -g main.cpp -o main
```

- `-g` includes debug info for use with `gdb`.

## Linking Libraries

```bash
g++ main.cpp -o main -lboost_system -lpthread
```

- Use `-l<library>` to link with libraries.
- Use `-L<path>` to specify library search paths.

## Preprocessor Flags

- `-DNAME=VALUE` defines macros for conditional compilation.

## Useful Flags

- `-I<path>`: Add include directory
- `-c`: Compile only, do not link
- `-o <output>`: Specify output file

## Example: Compile and Run

```bash
g++ -std=c++20 -Wall -O2 main.cpp -o main
./main
```

## Check Version

```bash
g++ --version
```

## Man Page

```bash
man g++
```

## More Help

- [GCC Documentation](https://gcc.gnu.org/onlinedocs/)
- [C++ Reference](https://en.cppreference.com/w/cpp/language/compiler)

---

This guide covers the basics. For advanced topics, explore the GCC documentation and experiment with different flags!

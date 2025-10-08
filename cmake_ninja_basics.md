# CMake & Ninja Build Basics

This guide covers the essentials for building C++ projects with CMake and Ninja.

## What is CMake?

- CMake is a cross-platform build system generator.
- It creates build files for tools like Ninja, Make, Visual Studio, etc.

## What is Ninja?

- Ninja is a fast, minimal build system.
- CMake can generate Ninja build files for efficient compilation.

## Typical Project Structure

```text
project_root/
├── CMakeLists.txt
├── src/
│   └── main.cpp
├── include/
│   └── myheader.hpp
└── build/
```

## Basic Build Steps

1. Create a build directory:

   ```bash
   mkdir build && cd build
   ```

2. Run CMake to generate Ninja build files:

   ```bash
   cmake -G Ninja ..
   ```

   - `-G Ninja` tells CMake to use Ninja as the build system.
   - You can add options, e.g. `-DCMAKE_BUILD_TYPE=Release`.

3. Build the project:

   ```bash
   ninja
   ```

   - Or use `cmake --build . --parallel` for parallel builds.

4. Run the executable:

   ```bash
   ./your_executable
   ```

## Useful CMake Options

- `-DCMAKE_BUILD_TYPE=Release` or `Debug`: Set build type.
- `-DCMAKE_CXX_STANDARD=20`: Set C++ standard.
- `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON`: Generate `compile_commands.json` for IDEs.

## Clean Build

```bash
ninja clean
```

## Re-run CMake (after changing CMakeLists.txt)

```bash
cmake .
```

## More Help

- [CMake Documentation](https://cmake.org/cmake/help/latest/)
- [Ninja Manual](https://ninja-build.org/manual.html)

---

This guide covers the basics. For advanced usage, explore the docs and experiment with CMake modules and Ninja features!

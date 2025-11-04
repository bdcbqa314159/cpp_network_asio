# Modern C++ Network Development with Boost.Asio

A Docker-based development environment for modern C++ network programming, focused on Boost.Asio and contemporary networking libraries.

## Features

### Modern C++ Toolchain

- **GCC 13** and **Clang 17** compilers
- **C++20** standard support
- **CMake** with **Ninja** build system
- **ccache** for faster compilation

### Network Programming Libraries

- **Boost.Asio** - Modern async I/O and networking
- **OpenSSL** - Cryptography and secure communications
- **libcurl** - HTTP/HTTPS client library
- **libevent**, **libev**, **libuv** - Event-driven programming
- **libpcap** - Packet capture and network analysis
- **Protocol Buffers** & **gRPC** - Modern RPC framework

### Development Tools

- **vcpkg** and **Conan** package managers
- **Google Test** & **Catch2** testing frameworks
- **Google Benchmark** for performance testing
- **fmt** & **spdlog** for logging
- **nlohmann/json** for JSON processing

### Enhanced Terminal Experience

- Colorized output with modern CLI tools
- **exa** (enhanced ls), **bat** (enhanced cat)
- **ripgrep** and **fd-find** for fast searching
- **btop** for system monitoring

## Quick Start

### Build the Docker Image

```bash
docker build -t cpp-network-asio .
```

### Run the Development Container

```bash
# Mount current directory and run interactively
docker run -it --rm -v $(pwd):/work cpp-network-asio

# For network applications that need port access
docker run -it --rm -p 8080:8080 -v $(pwd):/work cpp-network-asio

# With additional network capabilities
docker run -it --rm --cap-add=NET_ADMIN -v $(pwd):/work cpp-network-asio
```

## Building C++ Projects

### Basic CMake Project

```bash
# Create build directory
mkdir build && cd build

# Configure with CMake (using Ninja generator)
cmake -G Ninja -DCMAKE_BUILD_TYPE=Release ..

# Build
ninja

# Or use cmake --build
cmake --build . --parallel
```

### Using vcpkg Package Manager

```bash
# Install packages via vcpkg for network development
vcpkg install boost-asio boost-beast boost-url nlohmann-json fmt spdlog \
    openssl curl grpc protobuf benchmark gtest

# Configure CMake with vcpkg toolchain
cmake -G Ninja \
    -DCMAKE_TOOLCHAIN_FILE=/opt/vcpkg/scripts/buildsystems/vcpkg.cmake \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_CXX_STANDARD=20 \
    ..
```

### Using Conan Package Manager

```bash
# Create conanfile.txt with dependencies
echo "[requires]
boost/1.84.0
fmt/10.2.1
spdlog/1.13.0
nlohmann_json/3.11.3
openssl/3.2.0

[generators]
CMakeDeps
CMakeToolchain

[options]
boost:shared=False
openssl:shared=True" > conanfile.txt

# Install dependencies
conan install . --build=missing --profile:build=default --profile:host=default

# Configure and build
cmake -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake ..
ninja
```

## Example Projects

### Simple Boost.Asio TCP Server

```cpp
#include <boost/asio.hpp>
#include <iostream>

int main() {
    boost::asio::io_context io_context;
    boost::asio::ip::tcp::acceptor acceptor(io_context, 
        boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), 8080));
    
    std::cout << "Server listening on port 8080" << std::endl;
    // Server implementation here...
    
    return 0;
}
```

### Compile and Run Examples

```bash
# Simple compilation with Boost.Asio (modern approach - header-only)
g++-13 -std=c++20 -O2 -Wall -Wextra server.cpp -pthread -o server

# Or with Clang
clang++-17 -std=c++20 -O2 -Wall -Wextra server.cpp -pthread -o server

# With system libraries if needed
g++-13 -std=c++20 -O2 server.cpp -lboost_system -lssl -lcrypto -pthread -o server

# Run
./server
```

## Development Tips

### Compiler Selection

```bash
# Use GCC 13 (default)
export CXX=g++-13
export CC=gcc-13

# Or use Clang 17
export CXX=clang++-17
export CC=clang-17
```

### Code Formatting and Analysis

```bash
# Format code with clang-format
clang-format-17 -i *.cpp *.hpp

# Static analysis with clang-tidy
clang-tidy-17 *.cpp -- -std=c++20

# Check with cppcheck
cppcheck --enable=all --std=c++20 .
```

### Debugging and Profiling

```bash
# Debug with GDB
gdb ./your_program

# Debug with LLDB
lldb ./your_program

# Memory checking with Valgrind
valgrind --tool=memcheck --leak-check=full ./your_program

# Performance profiling
perf record ./your_program
perf report
```

### Network Testing

```bash
# Test network connectivity
netstat -tulpn
ss -tulpn

# Monitor network traffic
tcpdump -i any port 8080

# Test HTTP endpoints
curl -v http://localhost:8080
```

## Container Management

### Persistent Development

```bash
# Create a named volume for persistent storage
docker volume create cpp-workspace

# Run with persistent volume
docker run -it --rm -v cpp-workspace:/work cpp-network-asio

# Or bind mount a specific directory
docker run -it --rm -v /path/to/your/project:/work cpp-network-asio
```

### Multiple Sessions

```bash
# Run container in background
docker run -it -d --name cpp-dev -v $(pwd):/work cpp-network-asio

# Attach to running container
docker exec -it cpp-dev bash

# Stop container
docker stop cpp-dev && docker rm cpp-dev
```

## Useful Aliases (Already configured in container)

- `ll` - Enhanced directory listing with icons
- `tree` - Directory tree view with icons
- `cat` - Syntax-highlighted file viewing with bat
- `find` - Fast file finding with fd
- `grep` - Fast text search with ripgrep

## Troubleshooting

### Common Issues

- **Port binding**: Ensure ports are properly exposed with `-p` flag
- **Network access**: Use `--cap-add=NET_ADMIN` for advanced network operations
- **File permissions**: Check that mounted volumes have correct permissions

### Performance Optimization

- Use `ccache` for faster recompilation
- Enable parallel builds with `ninja` or `make -j$(nproc)`
- Use Release builds for performance testing

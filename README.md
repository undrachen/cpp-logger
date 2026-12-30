# cpp-logger

A lightweight, configurable logging library written in modern C++20.

`cpp-logger` provides a simple and flexible interface for logging application events, with support for multiple log levels, console and file output, automatic file rotation, and thread-safe logging.

## Features

- [x] Multiple log levels (`DEBUG`, `INFO`, `WARNING`, `ERROR`)
- [x] Console output with ANSI colors
- [x] File output
- [x] Timestamped log messages with millisecond precision
- [x] Log level filtering
- [x] Source location information (file and line)
- [x] Automatic file rotation based on file size
- [x] Configurable backup file retention
- [x] Thread-safe logging per logger instance
- [x] Unit testing with GoogleTest
- [ ] Continuous Integration with GitHub Actions

## Requirements

- C++20 compatible compiler
- CMake 3.20 or newer

## Build

Clone the repository:

```bash
git clone https://github.com/undrachen/cpp-logger.git
cd cpp-logger
```

Configure and build the project:

```bash
cmake -S . -B build
cmake --build build
```

## Run Tests

To build the unit test, enable CMake varaible `BUILD_TESTING` at configure time:

```bash
cmake -S . -B build -DBUILD_TESTING=ON
```

Once built, to execute the unit tests:

```bash
ctest --test-dir build --output-on-failure
```

## Usage

Include the logger header:

```cpp
#include <cpp_logger/logger.hpp>
```

Create a logger instance and start logging:

```cpp
#include <cpp_logger/logger.hpp>

int main()
{
    cpp_logger::Logger logger;

    logger.debug("Debug message");
    logger.info("Application started");
    logger.warning("Low battery");
    logger.error("Failed to initialize device");

    return 0;
}
```

### Configuration

**Log level filtering**

Set the minimum log level to control which messages are displayed:

```cpp
logger.setLogLevel(cpp_logger::LogLevel::Warning);
```

**Console colors**

Enable or disable ANSI color output:

```cpp
logger.setColorEnabled(false);
```

**File output**

Configure a file to store log messages, including the maximum file size and the number of backup files to retain:

```cpp
using namespace cpp_logger::literals;

auto maxSize = 10_MiB;
logger.setFile("app.log", maxSize, 3);
```

This example configures a maximum file size of 1 MiB and retains up to three backup files. To define file size, it uses the user-defined literals, provided as well as part of this library.

## Thread Safety

Logging operations and configuration changes are synchronized per logger instance, allowing multiple threads to safely use the same logger object.

The lifetime of the logger must be managed so that no thread accesses it after destruction.

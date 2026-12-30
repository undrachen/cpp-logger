/// \file
/// \brief Logger usage example.
///
/// Examples of the implementation of some common use cases of the Logger.

#include "cpp_logger/logger.hpp"
#include "cpp_logger/logger_literals.hpp"

using namespace cpp_logger::literals;

int main()
{
    cpp_logger::Logger logger;

    // Logger configuration
    logger.setLogLevel(cpp_logger::LogLevel::Debug);

    // Test log levels
    logger.debug("Hello from cpp-logger!");
    logger.info("Hello from cpp-logger!");
    logger.warning("Hello from cpp-logger!");
    logger.error("Hello from cpp-logger!");

    // Set color enabled
    logger.setColorEnabled(true);

    logger.debug("This is a colored message!");
    logger.info("This is a colored message!");
    logger.warning("This is a colored message!");
    logger.error("This is a colored message!");

    // Add file location
    logger.setFileLocationEnabled(true);

    logger.debug("Now you can see where you logged this!");
    logger.info("Now you can see where you logged this!");
    logger.warning("Now you can see where you logged this!");
    logger.error("Now you can see where you logged this!");

    // Configure a log file
    std::filesystem::path path = LOGGER_EXAMPLE_PATH;
    path /= "example.log";
    logger.setFile(path, 1_MiB, 3);

    logger.debug("You should be reading this from a file!");
    logger.info("You should be reading this from a file!");
    logger.warning("You should be reading this from a file!");
    logger.error("You should be reading this from a file!");

    return 0;
}

#include "cpp_logger/logger.hpp"

int main()
{
    cpp_logger::Logger logger;

    // Logger configuration
    logger.setLevel(cpp_logger::LogLevel::Debug);
    logger.setColorEnabled(true);
    logger.setFileLocationEnabled(true);

    std::filesystem::path path = LOGGER_EXAMPLE_PATH;
    path /= "example.log";
    logger.setFile(path);
    logger.setFileRotation(1024 * 1024, 3);

    logger.debug("Hello from cpp-logger!");
    logger.info("Hello from cpp-logger!");
    logger.warning("Hello from cpp-logger!");
    logger.error("Hello from cpp-logger!");

    return 0;
}

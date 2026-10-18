#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <filesystem>
#include <fstream>
#include <string_view>

namespace cpp_logger
{

enum class LogLevel
{
    Debug   = 0U,
    Info    = 1U,
    Warning = 2U,
    Error   = 3U
};

class Logger
{
    LogLevel mMinLevel{LogLevel::Debug};
    std::ofstream mLogFile;

    void log(LogLevel level, std::string_view message);

public:
    void setLevel(LogLevel level);
    void debug(std::string_view message);
    void info(std::string_view message);
    void warning(std::string_view message);
    void error(std::string_view message);
    void setFile(const std::filesystem::path &path);
};

}  // namespace cpp_logger

#endif  // LOGGER_HPP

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

enum class LogTarget
{
    Console = 0U,
    File    = 1U
};

class Logger
{
public:
    void setLevel(LogLevel level);
    void debug(std::string_view message);
    void info(std::string_view message);
    void warning(std::string_view message);
    void error(std::string_view message);
    std::string_view formatLogLevel(const LogLevel level, const LogTarget target);
    void setFile(const std::filesystem::path &path);
    void setColorEnabled(const bool enable);

private:
    void log(LogLevel level, std::string_view message);

    LogLevel      mMinLevel{LogLevel::Debug};
    bool          mColorEnabled{false};
    std::ofstream mLogFile;
};

}  // namespace cpp_logger

#endif  // LOGGER_HPP

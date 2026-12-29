#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <filesystem>
#include <fstream>
#include <mutex>
#include <source_location>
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
    void setLevel(const LogLevel level);
    void debug(std::string_view message, const std::source_location& location = std::source_location::current());
    void info(std::string_view message, const std::source_location& location = std::source_location::current());
    void warning(std::string_view message, const std::source_location& location = std::source_location::current());
    void error(std::string_view message, const std::source_location& location = std::source_location::current());
    std::string_view formatLogLevel(const LogLevel level, const LogTarget target);
    void setFile(const std::filesystem::path &path);
    void setColorEnabled(const bool enable);
    void setFileLocationEnabled(const bool enable);
    void setFileRotation(const uintmax_t maxFileSize, const size_t maxBackupFiles);

private:
    void log(const LogLevel level, const std::string_view message, const std::source_location& location);
    void rotateFile();

    LogLevel   mMinLevel{LogLevel::Debug};
    bool       mColorEnabled{false};
    bool       mFileLocationEnabled{false};
    uintmax_t  mMaxFileSize{0U};
    size_t     mMaxBackupFiles{0U};
    uintmax_t  mCurrentFileSize{0U};
    std::mutex mMutex;

    std::ofstream         mLogFile;
    std::filesystem::path mLogFilePath;
};

}  // namespace cpp_logger

#endif  // LOGGER_HPP

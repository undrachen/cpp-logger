#include "cpp_logger/logger.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{

std::tm getLocalTime(const std::time_t time)
{
    std::tm localTime;

#ifdef _WIN32
    localtime_s(&localTime, &time);
#else
    localtime_r(&time, &localTime);
#endif

    return localTime;
}

std::string getTimestampString()
{
    std::ostringstream timestamp;

    const auto now = std::chrono::system_clock::now();
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % std::chrono::seconds(1);

    const std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    const std::tm localTime = getLocalTime(currentTime);

    timestamp << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S")
              << '.'
              << std::setfill('0')
              << std::setw(3)
              << ms.count();

    return timestamp.str();
}

}  // namespace

namespace cpp_logger
{

static constexpr std::string_view logLevelToString(LogLevel level)
{
    switch(level)
    {
        case LogLevel::Debug:   return "[DEBUG] ";
        case LogLevel::Info:    return "[INFO] ";
        case LogLevel::Warning: return "[WARN] ";
        case LogLevel::Error:   return "[ERROR] ";
    }
    return "[UNKNOWN] ";
}

static constexpr std::string_view logLevelToColoredString(LogLevel level)
{
    switch(level)
    {
        case LogLevel::Debug:   return "\033[36m[DEBUG]\033[0m ";  // \033[36m - Cian
        case LogLevel::Info:    return "\033[32m[INFO]\033[0m ";   // \033[32m - Green
        case LogLevel::Warning: return "\033[33m[WARN]\033[0m ";   // \033[33m - Yellow
        case LogLevel::Error:   return "\033[31m[ERROR]\033[0m ";  // \033[31m - Red
    }  // All ending with '\033[0m' to reset color
    return "[UNKNOWN] ";
}

std::string_view Logger::formatLogLevel(const LogLevel level, const LogTarget target)
{
    if (mColorEnabled && (target == LogTarget::Console))
    {
        return logLevelToColoredString(level);
    }
    else
    {
        return logLevelToString(level);
    }
}

void Logger::debug(std::string_view message, const std::source_location& location)
{
    log(LogLevel::Debug, message, location);
}

void Logger::info(std::string_view message, const std::source_location& location)
{
    log(LogLevel::Info, message, location);
}

void Logger::warning(std::string_view message, const std::source_location& location)
{
    log(LogLevel::Warning, message, location);
}

void Logger::error(std::string_view message, const std::source_location& location)
{
    log(LogLevel::Error, message, location);
}

void Logger::log(const LogLevel level, const std::string_view message, const std::source_location& location)
{
    if (level >= mMinLevel)
    {
        const std::string timestamp = "[" + getTimestampString() + "] ";
        std::string sourceLocation = "";
        if (mFileLocationEnabled)
        {
            sourceLocation = "[" + std::string(location.file_name()) + ":" + std::to_string(location.line()) + "] ";
        }

        std::cout << timestamp << formatLogLevel(level, LogTarget::Console) << sourceLocation << message << '\n';

        if (mLogFile.is_open())
        {
            mLogFile << timestamp << formatLogLevel(level, LogTarget::File) << sourceLocation << message << '\n';
        }
    }
}

void Logger::setLevel(const LogLevel level)
{
    mMinLevel = level;
}

void Logger::setFile(const std::filesystem::path &path)
{
    std::ofstream newFile(path, std::ios::app);  // Open in append mode

    if (!newFile.is_open())
    {
        throw std::runtime_error("Failed to open file: " + path.string());
    }

    mLogFile = std::move(newFile);  // Move temp ofstream to mLogFile
}

void Logger::setColorEnabled(const bool enable)
{
    mColorEnabled = enable;
}

void Logger::setFileLocationEnabled(const bool enable)
{
    mFileLocationEnabled = true;
}

}  // namespace cpp_logger

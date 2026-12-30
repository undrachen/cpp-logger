/// \file
/// \brief Definition of Logger class methods.
///
/// Implementation of all methods declared in class Logger.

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
    std::lock_guard<std::mutex> lock(mMutex);

    if (level >= mMinLevel)
    {
        const std::string timestamp = "[" + getTimestampString() + "] ";
        std::string sourceLocation = "";
        if (mFileLocationEnabled)
        {
            sourceLocation = "[" + std::string(location.file_name()) + ":" + std::to_string(location.line()) + "] ";
        }

        // Log to console
        std::cout << timestamp << formatLogLevel(level, LogTarget::Console) << sourceLocation << message << '\n';

        // Log to file
        if (mLogFile.is_open() && mMaxFileSize > 0)
        {
            std::string nextMessage = timestamp + std::string(formatLogLevel(level, LogTarget::File)) + sourceLocation + std::string(message) + '\n';
            const auto nextMessageSize = nextMessage.size();
            if ((mCurrentFileSize + nextMessageSize) > mMaxFileSize)
            {
                rotateFile();
            }
            mLogFile << nextMessage;
            mCurrentFileSize += nextMessageSize;
        }
    }
}

void Logger::setLogLevel(const LogLevel level)
{
    std::lock_guard<std::mutex> lock(mMutex);
    mMinLevel = level;
}

void Logger::setFile(const std::filesystem::path &path, const uintmax_t maxFileSize, const size_t maxBackupFiles)
{
    std::lock_guard<std::mutex> lock(mMutex);
    std::ofstream newFile(path, std::ios::app);  // Open in append mode

    if (!newFile.is_open())
    {
        throw std::runtime_error("Failed to open file: " + path.string());
    }

    mLogFile = std::move(newFile);  // Move temp ofstream to mLogFile

    // Update data members
    mLogFilePath     = path;
    mCurrentFileSize = std::filesystem::file_size(path);
    mMaxFileSize     = maxFileSize;
    mMaxBackupFiles  = maxBackupFiles;
}

void Logger::setColorEnabled(const bool enable)
{
    std::lock_guard<std::mutex> lock(mMutex);
    mColorEnabled = enable;
}

void Logger::setFileLocationEnabled(const bool enable)
{
    std::lock_guard<std::mutex> lock(mMutex);
    mFileLocationEnabled = enable;
}

void Logger::rotateFile()
{
    std::error_code error;

    // Close current file
    if (!mLogFile.is_open())
    {
        throw std::runtime_error("Log file is not open");
    }
    mLogFile.close();

    std::filesystem::path buFileNameBase = mLogFilePath.string() + ".";

    if (mMaxBackupFiles > 0)
    {
        // Remove oldest backup file
        const std::filesystem::path oldestFile = buFileNameBase.string() + std::to_string(mMaxBackupFiles);
        if (std::filesystem::exists(oldestFile))
        {
            std::filesystem::remove(oldestFile, error);
        }

        // Shift existing backup files
        for (size_t i = mMaxBackupFiles; i > 1U; i--)
        {
            const auto source = buFileNameBase.string() + std::to_string(i - 1U);
            const auto destination = buFileNameBase.string() + std::to_string(i);

            if (std::filesystem::exists(source))
            {
                std::filesystem::rename(source, destination);
            }
        }

        // Move current file to backup
        std::filesystem::rename(mLogFilePath, buFileNameBase.string() + "1");
    }

    // Open a new active log file.
    mLogFile.open(mLogFilePath, std::ios::out | std::ios::app);
    if (!mLogFile.is_open())
    {
        throw std::runtime_error("Failed to reopen log file after rotation");
    }
    mCurrentFileSize = std::filesystem::file_size(mLogFilePath);
}

}  // namespace cpp_logger

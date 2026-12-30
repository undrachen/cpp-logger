/// \file
/// \brief Public Logger class header.
///
/// Provides declaration of Logger class and some useful type definitions.

#ifndef CppLogger_HPP
#define CppLogger_HPP

#include <filesystem>
#include <fstream>
#include <mutex>
#include <source_location>
#include <string_view>

namespace cpp_logger
{

/// \brief Represents the severity of a log message.
enum class LogLevel
{
    Debug   = 0U,  ///< Diagnostic information for debugging.
    Info    = 1U,  ///< General informational messages.
    Warning = 2U,  ///< Potential problems that require attention.
    Error   = 3U   ///< Errors encountered during execution.
};

/// \brief Possible log targets
enum class LogTarget
{
    Console = 0U,
    File    = 1U
};

/// \brief Provides configurable logging functionality.
class Logger
{
public:
    /// \brief Sets the minimum severity level for logging.
    ///
    /// Once minimum level is set, all lower messages shall be filtered out from logging.
    ///
    /// \param level Minimum severity level.
    void setLogLevel(const LogLevel level);

    /// \brief Writes a debug-level log message.
    ///
    /// \param message Message to log.
    /// \param location Source location of the caller. Automatically captured; should normally be omitted by the user.
    void debug(std::string_view message, const std::source_location& location = std::source_location::current());

    /// \brief Writes an informational log message.
    ///
    /// \param message Message to log.
    /// \param location Source location of the caller. Automatically captured; should normally be omitted by the user.
    void info(std::string_view message, const std::source_location& location = std::source_location::current());

    /// \brief Writes slightly highlighted warning message.
    ///
    /// \param message Message to log.
    /// \param location Source location of the caller. Automatically captured; should normally be omitted by the user.
    void warning(std::string_view message, const std::source_location& location = std::source_location::current());

    /// \brief Writes highlighted error message.
    ///
    /// \param message Message to log.
    /// \param location Source location of the caller. Automatically captured; should normally be omitted by the user.
    void error(std::string_view message, const std::source_location& location = std::source_location::current());

    /// \brief Enables file logging with automatic log rotation.
    ///
    /// Appends logged messages to the specified file. When the file reaches the configured size limit, it is rotated.
    /// If backups are enabled, the previous file is preserved with an indexed suffix. Otherwise, its contents are discarded.
    ///
    /// When the maximum number of backup files is reached, the oldest backup is discarded to make room for the newest one.
    ///
    /// If this method is never called, messages are logged only to the console.
    ///
    /// \param path Absolute or relative path to the log file.
    /// \param maxFileSize Maximum size of each log file, in bytes.
    /// \param maxBackupFiles Maximum number of backup files to retain. Set to 0 to disable backups.
    void setFile(const std::filesystem::path &path, const uintmax_t maxFileSize, const size_t maxBackupFiles);

    /// \brief Enables colored log level labels on console output.
    ///
    /// \param enable True to enable; false to disable.
    void setColorEnabled(const bool enable);

    /// \brief Enables writing the source location on each log message.
    ///
    /// \param enable True to enable; false to disable.
    void setFileLocationEnabled(const bool enable);

private:
    void log(const LogLevel level, const std::string_view message, const std::source_location& location);
    std::string_view formatLogLevel(const LogLevel level, const LogTarget target);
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

#endif  // CppLogger_HPP

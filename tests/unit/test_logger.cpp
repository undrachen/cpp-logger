/// \file
/// \brief Contains unit tests for the Logger class.
///
/// Tests logging severity levels, message formatting, and file output behavior.

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <source_location>
#include <sstream>
#include <streambuf>
#include <string_view>
#include <thread>
#include <vector>

#include "cpp_logger/logger.hpp"
#include "cpp_logger/logger_literals.hpp"

using namespace cpp_logger::literals;

struct LogFilteringCase
{
    cpp_logger::LogLevel minimumLevel;
    cpp_logger::LogLevel messageLevel;
};

// Fixture test classes
class CTestLoggerConsole : public testing::Test
{
public:
    void SetUp() override
    {
        mOriginalBuffer = std::cout.rdbuf(mStream.rdbuf());
    }

    void TearDown() override
    {
        std::cout.rdbuf(mOriginalBuffer);
    }

    std::string getCapturedStream()
    {
        return mStream.str();
    }

    void clearCapturedStream()
    {
        mStream.str({});
        mStream.clear();
    }

private:
    std::ostringstream mStream;
    std::streambuf *mOriginalBuffer;
};

class CTestLoggerFile : public testing::Test
{
public:
    void SetUp() override
    {
        // Create temp directory for output files
        mLogFilesDir /= "temp";
        std::filesystem::create_directory(mLogFilesDir);
        mLogFilePath = mLogFilesDir;
        mLogFilePath /= "test.log";

        // Hold cout buffer to prevent overhead console with testing logs
        mOriginalBuffer = std::cout.rdbuf(mStream.rdbuf());
    }

    void TearDown() override
    {
        // Remove temp directory
        // Responsibility of closing stream objects relays on each test
        std::filesystem::remove_all(mLogFilesDir);

        // Restore default cout buffer
        std::cout.rdbuf(mOriginalBuffer);
    }

    std::filesystem::path mLogFilePath;
    std::filesystem::path mLogFilesDir = LOGGER_TEST_PATH;

private:
    std::ostringstream mStream;
    std::streambuf *mOriginalBuffer;
};

// Fixture tests

TEST_F(CTestLoggerConsole, FormatsDebugMessageCorrectly)
{
    cpp_logger::Logger logger;
    logger.setLogLevel(cpp_logger::LogLevel::Debug);

    logger.debug("Temperature is normal");

    const std::string output = getCapturedStream();
    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[DEBUG\] Temperature is normal\n)");

    EXPECT_TRUE(std::regex_match(output, expectedFormat));
}

TEST_F(CTestLoggerConsole, FormatsInfoMessageCorrectly)
{
    cpp_logger::Logger logger;
    logger.setLogLevel(cpp_logger::LogLevel::Debug);

    logger.info("Temperature is increasing");

    const std::string output = getCapturedStream();
    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[INFO\] Temperature is increasing\n)");

    EXPECT_TRUE(std::regex_match(output, expectedFormat));
}

TEST_F(CTestLoggerConsole, FormatsWarningMessageCorrectly)
{
    cpp_logger::Logger logger;
    logger.setLogLevel(cpp_logger::LogLevel::Debug);

    logger.warning("Temperature is high");

    const std::string output = getCapturedStream();
    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[WARN\] Temperature is high\n)");

    EXPECT_TRUE(std::regex_match(output, expectedFormat));
}

TEST_F(CTestLoggerConsole, FormatsErrorMessageCorrectly)
{
    cpp_logger::Logger logger;
    logger.setLogLevel(cpp_logger::LogLevel::Debug);

    logger.error("Temperature is very high");

    const std::string output = getCapturedStream();
    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[ERROR\] Temperature is very high\n)");

    EXPECT_TRUE(std::regex_match(output, expectedFormat));
}

TEST_F(CTestLoggerConsole, FormatsColoredMessageCorrectly)
{
    cpp_logger::Logger logger;
    logger.setLogLevel(cpp_logger::LogLevel::Debug);
    logger.setColorEnabled(true);

    const std::regex redCode(R"(\x1B\[31m)");
    const std::regex yellowCode(R"(\x1B\[33m)");
    const std::regex greenCode(R"(\x1B\[32m)");
    const std::regex cianCode(R"(\x1B\[36m)");

    logger.error("Some message");
    std::string output = getCapturedStream();
    EXPECT_TRUE(std::regex_search(output, redCode));

    clearCapturedStream();
    logger.warning("Some message");
    output = getCapturedStream();
    EXPECT_TRUE(std::regex_search(output, yellowCode));

    clearCapturedStream();
    logger.info("Some message");
    output = getCapturedStream();
    EXPECT_TRUE(std::regex_search(output, greenCode));

    clearCapturedStream();
    logger.debug("Some message");
    output = getCapturedStream();
    EXPECT_TRUE(std::regex_search(output, cianCode));
}

TEST_F(CTestLoggerConsole, LogFileLocation)
{
    cpp_logger::Logger logger;
    logger.setLogLevel(cpp_logger::LogLevel::Debug);
    logger.setFileLocationEnabled(true);

    const std::string fileName{std::string(std::source_location::current().file_name())};
    int line;

    line = std::source_location::current().line() + 1;
    logger.error("Some message");
    std::string output = getCapturedStream();
    std::string expected = "[" + fileName + ":" + std::to_string(line) + "]";

    EXPECT_TRUE(output.find(expected) != std::string::npos);

    clearCapturedStream();
    line = std::source_location::current().line() + 1;
    logger.warning("Some message");
    output = getCapturedStream();
    expected = "[" + fileName + ":" + std::to_string(line) + "]";

    EXPECT_TRUE(output.find(expected) != std::string::npos);

    clearCapturedStream();
    line = std::source_location::current().line() + 1;
    logger.info("Some message");
    output = getCapturedStream();
    expected = "[" + fileName + ":" + std::to_string(line) + "]";

    EXPECT_TRUE(output.find(expected) != std::string::npos);

    clearCapturedStream();
    line = std::source_location::current().line() + 1;
    logger.debug("Some message");
    output = getCapturedStream();
    expected = "[" + fileName + ":" + std::to_string(line) + "]";

    EXPECT_TRUE(output.find(expected) != std::string::npos);
}

TEST_F(CTestLoggerFile, CreatesAndFillsLogFile)
{
    // Create a context scoped instance of Logger
    {
        cpp_logger::Logger logger;
        logger.setFile(mLogFilePath, 1_MiB, 0);

        logger.error("Some error message!");
    }

    std::ifstream logFile(mLogFilePath);
    std::string logSample;
    std::getline(logFile, logSample);
    logFile.close();

    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[ERROR\] Some error message!)");

    EXPECT_TRUE(std::regex_match(logSample, expectedFormat));
}

TEST_F(CTestLoggerFile, CreatesMulitpleLogFiles)
{
    std::filesystem::path basePath = mLogFilesDir;
    std::filesystem::path logPath1 = basePath / "test1.log";
    std::filesystem::path logPath2 = basePath / "test2.log";
    {
        cpp_logger::Logger logger;

        logger.setFile(logPath1, 1_MiB, 0);
        logger.error("First error message");

        logger.setFile(logPath2, 1_MiB, 0);
        logger.error("Second error message");
    }

    std::ifstream logFile1(logPath1);
    std::ifstream logFile2(logPath2);
    std::string logSample;

    const std::regex expectedLogFile1(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[ERROR\] First error message)");
    const std::regex expectedLogFile2(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[ERROR\] Second error message)");

    std::getline(logFile1, logSample);
    EXPECT_TRUE(std::regex_match(logSample, expectedLogFile1));

    std::getline(logFile2, logSample);
    EXPECT_TRUE(std::regex_match(logSample, expectedLogFile2));

    // Close ifstream objects
    logFile1.close();
    logFile2.close();
}

TEST_F(CTestLoggerFile, ThrowsExceptOnCreateFileError)
{
    cpp_logger::Logger logger;
    std::filesystem::path path = mLogFilesDir;
    path /= "non_existant_dir";  // Creating invalid path to trigger setFile() error
    path /= "test.log";

    EXPECT_THROW(logger.setFile(path, 1_KiB, 0), std::runtime_error);
}

TEST_F(CTestLoggerFile, FileRotatesOnSizeLimit)
{
    // Create a context scoped instance of Logger
    {
        cpp_logger::Logger logger;
        constexpr std::uintmax_t maxFileSize = 100;
        constexpr std::size_t maxBackupFiles = 3;
        logger.setFile(mLogFilePath, maxFileSize, maxBackupFiles);

        logger.info("First test message");
        logger.info("Second test message");
    }

    // Assert backup file exists
    std::filesystem::path buPath = mLogFilePath.string() + ".1";
    ASSERT_TRUE(std::filesystem::exists(buPath));

    // Verify file content
    std::ifstream buFile(buPath);
    std::string logSample;
    std::getline(buFile, logSample);
    EXPECT_TRUE(logSample.find("First test message") != std::string::npos);

    // Verify content in active file
    std::ifstream currentFile(mLogFilePath);
    std::getline(currentFile, logSample);
    EXPECT_TRUE(logSample.find("Second test message") != std::string::npos);

    // Closing stream objects
    buFile.close();
    currentFile.close();
}

TEST_F(CTestLoggerFile, FileRotatesAndRemovesOldest)
{
    // Create a context scoped instance of Logger
    {
        cpp_logger::Logger logger;
        constexpr std::uintmax_t maxFileSize = 100;
        constexpr std::size_t maxBackupFiles = 3;
        logger.setFile(mLogFilePath, maxFileSize, maxBackupFiles);

        logger.info("First test message");
        logger.info("Second test message");
        logger.info("Third test message");
        logger.info("Fourth test message");
        logger.info("Fifth test message");
    }

    // Verify max backup files limit
    ASSERT_FALSE(std::filesystem::exists(mLogFilePath.string() + ".4"));

    // Verify backup files content
    std::filesystem::path buPath3 = mLogFilePath.string() + ".3";
    ASSERT_TRUE(std::filesystem::exists(buPath3));
    std::ifstream buFile3(buPath3);
    std::string logSample;
    std::getline(buFile3, logSample);
    EXPECT_TRUE(logSample.find("Second test message") != std::string::npos);

    std::filesystem::path buPath2 = mLogFilePath.string() + ".2";
    ASSERT_TRUE(std::filesystem::exists(buPath2));
    std::ifstream buFile2(buPath2);
    std::getline(buFile2, logSample);
    EXPECT_TRUE(logSample.find("Third test message") != std::string::npos);

    std::filesystem::path buPath1 = mLogFilePath.string() + ".1";
    ASSERT_TRUE(std::filesystem::exists(buPath1));
    std::ifstream buFile1(buPath1);
    std::getline(buFile1, logSample);
    EXPECT_TRUE(logSample.find("Fourth test message") != std::string::npos);

    // Verify active file content
    std::ifstream currentFile(mLogFilePath);
    std::getline(currentFile, logSample);
    EXPECT_TRUE(logSample.find("Fifth test message") != std::string::npos);

    // File cleanup
    buFile1.close();
    buFile2.close();
    buFile3.close();
    currentFile.close();
}

TEST_F(CTestLoggerFile, LogFromMultipleThreads)
{
    constexpr int threadCount = 4;
    constexpr int messagesPerThread = 100;

    // Invoke Logger from multiple threads
    {
        cpp_logger::Logger logger;
        logger.setFile(mLogFilePath, 1_MiB, 0);

        std::vector<std::thread> threads;

        for (int i = 0; i < threadCount; ++i)
        {
            threads.emplace_back([&logger, i]()
            {
                for (int j = 0; j < messagesPerThread; ++j)
                {
                    logger.info(
                        "Thread " + std::to_string(i) +
                        " message " + std::to_string(j)
                    );
                }
            });
        }

        for (auto& thread : threads)
        {
            thread.join();
        }
    }

    // Verify number of lines
    std::ifstream output(mLogFilePath);
    std::string line;
    uint16_t lineCount = 0U;

    while (std::getline(output, line))
    {
        lineCount++;
    }
    EXPECT_TRUE(lineCount == (threadCount * messagesPerThread));

    // Close stream objects
    output.close();
}

TEST_F(CTestLoggerFile, RotateFileFromMultipleThreads)
{
    constexpr int threadCount = 4;
    constexpr int messagesPerThread = 100;

    // Invoke Logger from multiple threads
    {
        cpp_logger::Logger logger;
        logger.setFile(mLogFilePath, 8_KiB, 2);

        std::vector<std::thread> threads;

        for (int i = 0; i < threadCount; ++i)
        {
            threads.emplace_back([&logger, i]()
            {
                for (int j = 0; j < messagesPerThread; ++j)
                {
                    logger.info(
                        "Thread " + std::to_string(i) +
                        " message " + std::to_string(j)
                    );
                }
            });
        }

        for (auto& thread : threads)
        {
            thread.join();
        }
    }

    // Verify number of lines accross all files
    std::vector<std::ifstream> files{};
    files.emplace_back(mLogFilePath);
    files.emplace_back(std::ifstream(mLogFilePath.string()+".1"));
    files.emplace_back(std::ifstream(mLogFilePath.string()+".2"));
    std::string line;
    uint16_t lineCount = 0U;

    for (auto& file : files)
    {
        while (std::getline(file, line))
        {
            lineCount++;
        }
    }
    EXPECT_TRUE(lineCount == (threadCount * messagesPerThread));

    // Close all stream objects
    for (auto& file : files)
    {
        file.close();
    }
}

// Paremeterized test class
class LoggerFilteringTest : public CTestLoggerConsole,
                                public testing::WithParamInterface<LogFilteringCase>
{
};

// Parameterized tests

TEST_P(LoggerFilteringTest, FilterConsoleLogLevel)
{
    const LogFilteringCase& testCase = GetParam();

    cpp_logger::Logger logger;
    logger.setLogLevel(testCase.minimumLevel);

    switch (testCase.messageLevel)
    {
        case cpp_logger::LogLevel::Debug:
            logger.debug("Test message");
            break;

        case cpp_logger::LogLevel::Info:
            logger.info("Test message");
            break;

        case cpp_logger::LogLevel::Warning:
            logger.warning("Test message");
            break;

        case cpp_logger::LogLevel::Error:
            logger.error("Test message");
            break;
    }

    if (testCase.messageLevel >= testCase.minimumLevel)
    {
        EXPECT_FALSE(getCapturedStream().empty());
    }
    else
    {
        EXPECT_TRUE(getCapturedStream().empty());
    }
}

TEST_P(LoggerFilteringTest, FilterFileLogLevel)
{
    const LogFilteringCase& testCase = GetParam();

    std::filesystem::path path = LOGGER_TEST_PATH;
    path /= "test.log";
    {
        cpp_logger::Logger logger;
        logger.setLogLevel(testCase.minimumLevel);
        logger.setFile(path, 1_MiB, 0);

        switch (testCase.messageLevel)
        {
            case cpp_logger::LogLevel::Debug:
                logger.debug("Test message");
                break;

            case cpp_logger::LogLevel::Info:
                logger.info("Test message");
                break;

            case cpp_logger::LogLevel::Warning:
                logger.warning("Test message");
                break;

            case cpp_logger::LogLevel::Error:
                logger.error("Test message");
                break;
        }
    }

    std::ifstream logFile(path);
    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[(.+)\] Test message)");

    if (testCase.messageLevel >= testCase.minimumLevel)
    {
        std::string logSample;
        std::getline(logFile, logSample);
        EXPECT_TRUE(std::regex_match(logSample, expectedFormat));
    }
    else
    {
        EXPECT_TRUE(logFile.peek() == std::ifstream::traits_type::eof());
    }
    logFile.close();
    std::filesystem::remove(path);
}

INSTANTIATE_TEST_SUITE_P(
    AllLogLevels,
    LoggerFilteringTest,
    testing::Values(
        LogFilteringCase{
            cpp_logger::LogLevel::Debug,
            cpp_logger::LogLevel::Debug,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Debug,
            cpp_logger::LogLevel::Info,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Debug,
            cpp_logger::LogLevel::Warning,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Debug,
            cpp_logger::LogLevel::Error,
        },

        LogFilteringCase{
            cpp_logger::LogLevel::Info,
            cpp_logger::LogLevel::Debug,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Info,
            cpp_logger::LogLevel::Info,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Info,
            cpp_logger::LogLevel::Warning,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Info,
            cpp_logger::LogLevel::Error,
        },

        LogFilteringCase{
            cpp_logger::LogLevel::Warning,
            cpp_logger::LogLevel::Debug,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Warning,
            cpp_logger::LogLevel::Info,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Warning,
            cpp_logger::LogLevel::Warning,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Warning,
            cpp_logger::LogLevel::Error,
        },

        LogFilteringCase{
            cpp_logger::LogLevel::Error,
            cpp_logger::LogLevel::Debug,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Error,
            cpp_logger::LogLevel::Info,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Error,
            cpp_logger::LogLevel::Warning,
        },
        LogFilteringCase{
            cpp_logger::LogLevel::Error,
            cpp_logger::LogLevel::Error,
        }
    )
);

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <streambuf>
#include <string_view>

#include "cpp_logger/logger.hpp"

struct LogFilteringCase
{
    cpp_logger::LogLevel minimumLevel;
    cpp_logger::LogLevel messageLevel;
};

// Fixture test class
class CTestLogger : public testing::Test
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

// Fixture tests

TEST_F(CTestLogger, FormatsDebugMessageCorrectly)
{
    cpp_logger::Logger logger;
    logger.setLevel(cpp_logger::LogLevel::Debug);

    logger.debug("Temperature is normal");

    const std::string output = getCapturedStream();
    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[DEBUG\] Temperature is normal\n)");

    EXPECT_TRUE(std::regex_match(output, expectedFormat));
}

TEST_F(CTestLogger, FormatsInfoMessageCorrectly)
{
    cpp_logger::Logger logger;
    logger.setLevel(cpp_logger::LogLevel::Debug);

    logger.info("Temperature is increasing");

    const std::string output = getCapturedStream();
    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[INFO\] Temperature is increasing\n)");

    EXPECT_TRUE(std::regex_match(output, expectedFormat));
}

TEST_F(CTestLogger, FormatsWarningMessageCorrectly)
{
    cpp_logger::Logger logger;
    logger.setLevel(cpp_logger::LogLevel::Debug);

    logger.warning("Temperature is high");

    const std::string output = getCapturedStream();
    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[WARN\] Temperature is high\n)");

    EXPECT_TRUE(std::regex_match(output, expectedFormat));
}

TEST_F(CTestLogger, FormatsErrorMessageCorrectly)
{
    cpp_logger::Logger logger;
    logger.setLevel(cpp_logger::LogLevel::Debug);

    logger.error("Temperature is very high");

    const std::string output = getCapturedStream();
    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[ERROR\] Temperature is very high\n)");

    EXPECT_TRUE(std::regex_match(output, expectedFormat));
}

TEST_F(CTestLogger, FormatsColoredMessageCorrectly)
{
    cpp_logger::Logger logger;
    logger.setLevel(cpp_logger::LogLevel::Debug);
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

TEST_F(CTestLogger, LogFileLocation)
{
    cpp_logger::Logger logger;
    logger.setLevel(cpp_logger::LogLevel::Debug);
    logger.setFileLocationEnabled(true);

    bool fileNameExists{false};
    bool lineNumberExists{false};
    const std::string fileName(std::string(__FILE_NAME__));
    int line;

    line = __LINE__ + 1;
    logger.error("Some message");
    std::string output = getCapturedStream();
    fileNameExists = output.find(fileName) != std::string::npos;
    lineNumberExists = output.find(std::to_string(line)) != std::string::npos;

    EXPECT_TRUE(fileNameExists && lineNumberExists);

    clearCapturedStream();
    line = __LINE__ + 1;
    logger.warning("Some message");
    output = getCapturedStream();
    fileNameExists = output.find(fileName) != std::string::npos;
    lineNumberExists = output.find(std::to_string(line)) != std::string::npos;

    EXPECT_TRUE(fileNameExists && lineNumberExists);

    clearCapturedStream();
    line = __LINE__ + 1;
    logger.info("Some message");
    output = getCapturedStream();
    fileNameExists = output.find(fileName) != std::string::npos;
    lineNumberExists = output.find(std::to_string(line)) != std::string::npos;

    EXPECT_TRUE(fileNameExists && lineNumberExists);

    clearCapturedStream();
    line = __LINE__ + 1;
    logger.debug("Some message");
    output = getCapturedStream();
    fileNameExists = output.find(fileName) != std::string::npos;
    lineNumberExists = output.find(std::to_string(line)) != std::string::npos;

    EXPECT_TRUE(fileNameExists && lineNumberExists);
}

TEST_F(CTestLogger, CreatesAndFillsLogFile)
{
    std::filesystem::path path = LOGGER_TEST_PATH;
    path /= "test.log";
    {
        cpp_logger::Logger logger;
        logger.setFile(path);

        logger.error("Some error message!");
    }

    std::ifstream logFile(path);
    std::string logSample;
    std::getline(logFile, logSample);
    logFile.close();
    std::filesystem::remove(path);

    const std::regex expectedFormat(R"(\[\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}\.\d{3}\] \[ERROR\] Some error message!)");

    EXPECT_TRUE(std::regex_match(logSample, expectedFormat));
}

TEST_F(CTestLogger, CreatesMulitpleLogFiles)
{
    std::filesystem::path basePath = LOGGER_TEST_PATH;
    std::filesystem::path logPath1 = basePath / "test1.log";
    std::filesystem::path logPath2 = basePath / "test2.log";
    {
        cpp_logger::Logger logger;

        logger.setFile(logPath1);
        logger.error("First error message");

        logger.setFile(logPath2);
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

    // Close ifstream objects and remove files
    logFile1.close();
    std::filesystem::remove(logPath1);
    logFile2.close();
    std::filesystem::remove(logPath2);
}

TEST_F(CTestLogger, ThrowsExceptOnCreateFileError)
{
    cpp_logger::Logger logger;
    std::filesystem::path path = LOGGER_TEST_PATH;
    path /= "non_existant_dir";  // Creating invalid path to trigger setFile() error
    path /= "test.log";

    EXPECT_THROW(logger.setFile(path), std::runtime_error);
}

// Paremeterized test class
class LoggerFilteringTest : public CTestLogger,
                            public testing::WithParamInterface<LogFilteringCase>
{
};

// Parameterized tests

TEST_P(LoggerFilteringTest, FilterConsoleLogLevel)
{
    const LogFilteringCase& testCase = GetParam();

    cpp_logger::Logger logger;
    logger.setLevel(testCase.minimumLevel);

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
        logger.setLevel(testCase.minimumLevel);
        logger.setFile(path);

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

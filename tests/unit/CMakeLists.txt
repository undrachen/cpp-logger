add_executable(test_logger test_logger.cpp)

target_link_libraries(test_logger
    PRIVATE
        cpp_logger
        GTest::gtest_main
)

target_compile_definitions(test_logger
    PRIVATE
        LOGGER_TEST_PATH="${CMAKE_CURRENT_LIST_DIR}"
)

gtest_discover_tests(test_logger)

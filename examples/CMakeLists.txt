add_executable(logger_example
    basic.cpp
)

target_link_libraries(logger_example
    PRIVATE
        cpp_logger
)

target_compile_definitions(logger_example
    PRIVATE
        LOGGER_EXAMPLE_PATH="${CMAKE_CURRENT_LIST_DIR}"
)

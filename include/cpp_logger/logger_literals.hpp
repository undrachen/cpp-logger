#pragma once

#include <cstdint>

namespace cpp_logger
{
namespace literals
{

constexpr std::uintmax_t operator""_KiB(unsigned long long value)
{
    return value * 1024;
}

constexpr std::uintmax_t operator""_MiB(unsigned long long value)
{
    return value * 1024 * 1024;
}

constexpr std::uintmax_t operator""_GiB(unsigned long long value)
{
    return value * 1024 * 1024 * 1024;
}
}
}

/// \file
/// \brief Provides user-defined literals for binary file-size units.
///
/// Defines convenient suffixes for expressing sizes in kibibytes (KiB),
/// mebibytes (MiB), and gibibytes (GiB).
///
/// All literals return their equivalent size in bytes.
///
/// Example usage:
/// \code{.cpp}
/// using namespace cpp_logger::literals;
///
/// auto maxSize = 10_MiB; // 10 * 1024ULL * 1024ULL bytes
/// logger.setFile("app.log", maxSize, 3);
/// \endcode

#ifndef CppLoggerLiterals_HPP
#define CppLoggerLiterals_HPP

#include <cstdint>

namespace cpp_logger
{

/// \brief Provides user-defined literals for binary file-size units.
namespace literals
{

/// \brief Converts kibibytes (KiB) to bytes.
///
/// \param value Size in kibibytes.
/// \return Equivalent size in bytes.
constexpr std::uintmax_t operator""_KiB(unsigned long long value)
{
    return value * 1024ULL;
}

/// \brief Converts mebibytes (MiB) to bytes.
///
/// \param value Size in mebibytes.
/// \return Equivalent size in bytes.
constexpr std::uintmax_t operator""_MiB(unsigned long long value)
{
    return value * 1024ULL * 1024ULL;
}

/// \brief Converts gibibytes (GiB) to bytes.
///
/// \param value Size in gibibytes.
/// \return Equivalent size in bytes.
constexpr std::uintmax_t operator""_GiB(unsigned long long value)
{
    return value * 1024ULL * 1024ULL * 1024ULL;
}

} // namespace literals
} // namespace cpp_logger

#endif // CppLoggerLiterals_HPP
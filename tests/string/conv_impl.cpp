#if defined(_MSC_VER)
#    define _CRT_SECURE_NO_WARNINGS
#endif

#include "conv_impl.h"

#include "fmt/compile.h"

#include <uxs/string_conv.h>

#include <cstdint>
#include <cstdio>

#if HAS_CPP_LIB_CHARCONV != 0
#    include <charconv>
#endif

#if HAS_CPP_LIB_FORMAT != 0
#    include <format>
#endif

#if defined(_MSC_VER)
#    define INT64_FMT_STRING "%lld"
#else
#    define INT64_FMT_STRING "%ld"
#endif

// --------------------------

template<>
std::size_t libc_sprintf(char* first, char* /*last*/, std::int64_t val) {
    return std::sprintf(first, INT64_FMT_STRING, val);
}
template<>
std::size_t libc_sprintf(char* first, char* /*last*/, double val) {
    return std::sprintf(first, "%.17lg", val);
}
template<>
std::size_t libc_sprintf_2(char* first, char* /*last*/, double val, int prec) {
    return std::sprintf(first, "%.*lg", prec, val);
}

template<>
std::size_t libc_sscanf(std::string_view s, std::int64_t& val) {
    return std::sscanf(s.data(), INT64_FMT_STRING, &val);
}
template<>
std::size_t libc_sscanf(std::string_view s, float& val) {
    return std::sscanf(s.data(), "%f", &val);
}
template<>
std::size_t libc_sscanf(std::string_view s, double& val) {
    return std::sscanf(s.data(), "%lf", &val);
}

// --------------------------

template<>
std::size_t uxs_to_chars(char* first, char* /*last*/, std::int64_t val) {
    return uxs::to_chars(first, val) - first;
}
template<>
std::size_t uxs_to_chars(char* first, char* /*last*/, double val) {
    return uxs::to_chars(first, val) - first;
}
template<>
std::size_t uxs_to_chars_2(char* first, char* /*last*/, double val, int prec) {
    return uxs::to_chars(first, val, uxs::fmt_opts{uxs::fmt_flags::none, prec}) - first;
}

template<>
std::size_t uxs_from_chars(std::string_view s, std::int64_t& val) {
    return uxs::from_chars(s.data(), s.data() + s.size(), val).ptr - s.data();
}
template<>
std::size_t uxs_from_chars(std::string_view s, double& val) {
    return uxs::from_chars(s.data(), s.data() + s.size(), val).ptr - s.data();
}

// --------------------------

#if HAS_CPP_LIB_CHARCONV != 0

template<>
std::size_t std_to_chars(char* first, char* last, std::int64_t val) {
    return std::to_chars(first, last, val).ptr - first;
}
#    if HAS_TO_CHARS_IMPLEMENTATION_FOR_FP != 0
template<>
std::size_t std_to_chars(char* first, char* last, double val) {
    return std::to_chars(first, last, val).ptr - first;
}
template<>
std::size_t std_to_chars_2(char* first, char* last, double val, int prec) {
    return std::to_chars(first, last, val, std::chars_format::general, prec).ptr - first;
}
#    endif

template<>
std::size_t std_from_chars(std::string_view s, std::int64_t& val) {
    return std::from_chars(s.data(), s.data() + s.size(), val).ptr - s.data();
}
#    if HAS_FROM_CHARS_IMPLEMENTATION_FOR_FP != 0
template<>
std::size_t std_from_chars(std::string_view s, double& val) {
    return std::from_chars(s.data(), s.data() + s.size(), val).ptr - s.data();
}
#    endif

#endif

// --------------------------

template<>
std::size_t fmt_format_to(char* first, char* /*last*/, std::int64_t val) {
    return fmt::format_to(first, FMT_COMPILE("{}"), val) - first;
}
template<>
std::size_t fmt_format_to(char* first, char* /*last*/, double val) {
    return fmt::format_to(first, FMT_COMPILE("{}"), val) - first;
}
template<>
std::size_t fmt_format_to_2(char* first, char* /*last*/, double val, int prec) {
    return fmt::format_to(first, FMT_COMPILE("{:.{}}"), val, prec) - first;
}

// --------------------------

#if HAS_CPP_LIB_FORMAT != 0
template<>
std::size_t std_format_to(char* first, char* /*last*/, std::int64_t val) {
    return std::format_to(first, "{}", val) - first;
}
template<>
std::size_t std_format_to(char* first, char* /*last*/, double val) {
    return std::format_to(first, "{}", val) - first;
}
template<>
std::size_t std_format_to_2(char* first, char* /*last*/, double val, int prec) {
    return std::format_to(first, "{:.{}}", val, prec) - first;
}
#endif

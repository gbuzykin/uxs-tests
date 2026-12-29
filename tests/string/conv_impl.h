#pragma once

#include <uxs/common.h>
#include <uxs/string_view.h>

#include <cstddef>

#if __cplusplus >= 201703L && UXS_HAS_INCLUDE(<charconv>)
#    define HAS_CPP_LIB_CHARCONV 1
#    if _MSC_VER >= 1930 || __GLIBCXX__ >= 20240904 || _LIBCPP_VERSION >= 220000
#        define HAS_TO_CHARS_IMPLEMENTATION_FOR_FP 1
#    endif
#    if _MSC_VER >= 1930 || __GLIBCXX__ >= 20240904 || _LIBCPP_VERSION >= 220000
#        define HAS_FROM_CHARS_IMPLEMENTATION_FOR_FP 1
#    endif
#endif

#if __cplusplus >= 202002L && UXS_HAS_INCLUDE(<format>)
#    define HAS_CPP_LIB_FORMAT 1
#endif

template<typename Ty>
std::size_t libc_sprintf(char* first, char* last, Ty val);
template<typename Ty>
std::size_t libc_sprintf_2(char* first, char* last, Ty val, int prec);
template<typename Ty>
std::size_t libc_sscanf(std::string_view s, Ty& val);

template<typename Ty>
std::size_t uxs_to_chars(char* first, char* last, Ty val);
template<typename Ty>
std::size_t uxs_to_chars_2(char* first, char* last, Ty val, int prec);
template<typename Ty>
std::size_t uxs_from_chars(std::string_view s, Ty& val);

template<typename Ty>
std::size_t std_to_chars(char* first, char* last, Ty val);
template<typename Ty>
std::size_t std_to_chars_2(char* first, char* last, Ty val, int prec);
template<typename Ty>
std::size_t std_from_chars(std::string_view s, Ty& val);

template<typename Ty>
std::size_t fmt_format_to(char* first, char* last, Ty val);
template<typename Ty>
std::size_t fmt_format_to_2(char* first, char* last, Ty val, int prec);

template<typename Ty>
std::size_t std_format_to(char* first, char* last, Ty val);
template<typename Ty>
std::size_t std_format_to_2(char* first, char* last, Ty val, int prec);

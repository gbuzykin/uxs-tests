#if defined(_MSC_VER)
#    define _CRT_SECURE_NO_WARNINGS
#endif

#include "fmt/format.h"  // IWYU pragma: keep

#include "uxs_testsuite/suite.h"

#include <uxs/common.h>
#include <uxs/format_common.h>
#include <uxs/format_engine.h>
#include <uxs/format_ranges.h>
#include <uxs/guid.h>
#include <uxs/io/oflatbuf.h>
#include <uxs/membuffer.h>
#include <uxs/optional.h>
#include <uxs/string_conv.h>
#include <uxs/string_utf.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <iomanip>
#include <ios>
#include <list>
#include <locale>
#include <map>
#include <ostream>
#include <set>
#include <sstream>
#include <tuple>
#include <vector>

#if __cplusplus >= 202002L && UXS_HAS_INCLUDE(<format>)
#    include <format>
#    define HAS_CPP_LIB_FORMAT 1
#endif

#if __cplusplus >= 201703L && UXS_HAS_INCLUDE(<filesystem>)
#    include <uxs/format_fs.h>  // IWYU pragma: keep
#endif

#if __cplusplus >= 202002L && UXS_HAS_INCLUDE(<chrono>)
#    include <uxs/format_chrono.h>  // IWYU pragma: keep
#endif

#define MUST_THROW(...) \
    do { \
        try { \
            __VA_ARGS__; \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, #__VA_ARGS__)); \
        } catch (const uxs::format_error& e) { (void)e; } \
    } while (false)

STATIC_VERIFY(uxs::fmt::arg_type_index<bool, char>::value == uxs::fmt::index_t::boolean);
STATIC_VERIFY(uxs::fmt::arg_type_index<char, char>::value == uxs::fmt::index_t::character);
STATIC_VERIFY(uxs::fmt::arg_type_index<wchar_t, char>::value == uxs::fmt::index_t::character);
STATIC_VERIFY(uxs::fmt::arg_type_index<signed char, char>::value == uxs::fmt::index_t::integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<signed short, char>::value == uxs::fmt::index_t::integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<signed, char>::value == uxs::fmt::index_t::integer);
STATIC_VERIFY(sizeof(signed long) == sizeof(signed long long) ?
                  uxs::fmt::arg_type_index<signed long, char>::value == uxs::fmt::index_t::long_integer :
                  uxs::fmt::arg_type_index<signed long, char>::value == uxs::fmt::index_t::integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<signed long long, char>::value == uxs::fmt::index_t::long_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<unsigned char, char>::value == uxs::fmt::index_t::unsigned_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<unsigned short, char>::value == uxs::fmt::index_t::unsigned_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<unsigned, char>::value == uxs::fmt::index_t::unsigned_integer);
STATIC_VERIFY(sizeof(unsigned long) == sizeof(unsigned long long) ?
                  uxs::fmt::arg_type_index<unsigned long, char>::value == uxs::fmt::index_t::unsigned_long_integer :
                  uxs::fmt::arg_type_index<unsigned long, char>::value == uxs::fmt::index_t::unsigned_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<unsigned long long, char>::value == uxs::fmt::index_t::unsigned_long_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<float, char>::value == uxs::fmt::index_t::single_precision);
STATIC_VERIFY(uxs::fmt::arg_type_index<double, char>::value == uxs::fmt::index_t::double_precision);
STATIC_VERIFY(uxs::fmt::arg_type_index<long double, char>::value == uxs::fmt::index_t::long_double_precision);
STATIC_VERIFY(uxs::fmt::arg_type_index<uxs::guid, char>::value == uxs::fmt::index_t::custom);

STATIC_VERIFY(uxs::fmt::arg_type_index<bool, wchar_t>::value == uxs::fmt::index_t::boolean);
STATIC_VERIFY(uxs::fmt::arg_type_index<char, wchar_t>::value == uxs::fmt::index_t::character);
STATIC_VERIFY(uxs::fmt::arg_type_index<wchar_t, wchar_t>::value == uxs::fmt::index_t::character);
STATIC_VERIFY(uxs::fmt::arg_type_index<signed char, wchar_t>::value == uxs::fmt::index_t::integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<signed short, wchar_t>::value == uxs::fmt::index_t::integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<signed, wchar_t>::value == uxs::fmt::index_t::integer);
STATIC_VERIFY(sizeof(signed long) == sizeof(signed long long) ?
                  uxs::fmt::arg_type_index<signed long, wchar_t>::value == uxs::fmt::index_t::long_integer :
                  uxs::fmt::arg_type_index<signed long, wchar_t>::value == uxs::fmt::index_t::integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<signed long long, wchar_t>::value == uxs::fmt::index_t::long_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<unsigned char, wchar_t>::value == uxs::fmt::index_t::unsigned_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<unsigned short, wchar_t>::value == uxs::fmt::index_t::unsigned_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<unsigned, wchar_t>::value == uxs::fmt::index_t::unsigned_integer);
STATIC_VERIFY(sizeof(unsigned long) == sizeof(unsigned long long) ?
                  uxs::fmt::arg_type_index<unsigned long, wchar_t>::value == uxs::fmt::index_t::unsigned_long_integer :
                  uxs::fmt::arg_type_index<unsigned long, wchar_t>::value == uxs::fmt::index_t::unsigned_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<unsigned long long, wchar_t>::value == uxs::fmt::index_t::unsigned_long_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<float, wchar_t>::value == uxs::fmt::index_t::single_precision);
STATIC_VERIFY(uxs::fmt::arg_type_index<double, wchar_t>::value == uxs::fmt::index_t::double_precision);
STATIC_VERIFY(uxs::fmt::arg_type_index<long double, wchar_t>::value == uxs::fmt::index_t::long_double_precision);
STATIC_VERIFY(uxs::fmt::arg_type_index<uxs::guid, wchar_t>::value == uxs::fmt::index_t::custom);

#if defined(_MSC_VER)
STATIC_VERIFY(uxs::fmt::arg_type_index<unsigned __int64, char>::value == uxs::fmt::index_t::unsigned_long_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<signed __int64, char>::value == uxs::fmt::index_t::long_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<unsigned __int64, wchar_t>::value == uxs::fmt::index_t::unsigned_long_integer);
STATIC_VERIFY(uxs::fmt::arg_type_index<signed __int64, wchar_t>::value == uxs::fmt::index_t::long_integer);
#endif

STATIC_VERIFY(uxs::fmt::type_index<bool, char>::value == uxs::fmt::index_t::boolean);
STATIC_VERIFY(uxs::fmt::type_index<char32_t, char>::value == uxs::fmt::index_t::character);
STATIC_VERIFY(uxs::fmt::type_index<char32_t, wchar_t>::value == uxs::fmt::index_t::character);
STATIC_VERIFY(uxs::fmt::type_index<std::int32_t, char>::value == uxs::fmt::index_t::integer);
STATIC_VERIFY(uxs::fmt::type_index<std::int64_t, char>::value == uxs::fmt::index_t::long_integer);
STATIC_VERIFY(uxs::fmt::type_index<std::uint32_t, char>::value == uxs::fmt::index_t::unsigned_integer);
STATIC_VERIFY(uxs::fmt::type_index<std::uint64_t, char>::value == uxs::fmt::index_t::unsigned_long_integer);
STATIC_VERIFY(uxs::fmt::type_index<float, char>::value == uxs::fmt::index_t::single_precision);
STATIC_VERIFY(uxs::fmt::type_index<double, char>::value == uxs::fmt::index_t::double_precision);
STATIC_VERIFY(uxs::fmt::type_index<long double, char>::value == uxs::fmt::index_t::long_double_precision);
STATIC_VERIFY(uxs::fmt::type_index<const void*, char>::value == uxs::fmt::index_t::pointer);
STATIC_VERIFY(uxs::fmt::type_index<std::string_view, char>::value == uxs::fmt::index_t::string);
STATIC_VERIFY(uxs::fmt::type_index<std::wstring_view, wchar_t>::value == uxs::fmt::index_t::string);
STATIC_VERIFY(uxs::fmt::type_index<uxs::fmt::custom_arg_handle<char>, char>::value == uxs::fmt::index_t::custom);
STATIC_VERIFY(uxs::fmt::type_index<uxs::fmt::custom_arg_handle<wchar_t>, wchar_t>::value == uxs::fmt::index_t::custom);

template<typename CharT>
struct my_char_traits : std::char_traits<CharT> {};

STATIC_VERIFY(uxs::is_formattable<bool, char>::value);
STATIC_VERIFY(uxs::is_formattable<char, char>::value);
STATIC_VERIFY(uxs::is_formattable<wchar_t, char>::value);
STATIC_VERIFY(uxs::is_formattable<const char*, char>::value);
STATIC_VERIFY(uxs::is_formattable<const wchar_t*, char>::value);
STATIC_VERIFY(uxs::is_formattable<std::string_view, char>::value);
STATIC_VERIFY(uxs::is_formattable<std::wstring_view, char>::value);
STATIC_VERIFY(uxs::is_formattable<std::string, char>::value);
STATIC_VERIFY(uxs::is_formattable<std::wstring, char>::value);
STATIC_VERIFY(uxs::is_formattable<std::basic_string_view<char, my_char_traits<char>>, char>::value);
STATIC_VERIFY(uxs::is_formattable<std::basic_string<char, my_char_traits<char>>, char>::value);
STATIC_VERIFY(uxs::is_formattable<std::int32_t, char>::value);
STATIC_VERIFY(uxs::is_formattable<std::int64_t, char>::value);
STATIC_VERIFY(uxs::is_formattable<std::uint32_t, char>::value);
STATIC_VERIFY(uxs::is_formattable<std::uint64_t, char>::value);
STATIC_VERIFY(uxs::is_formattable<float, char>::value);
STATIC_VERIFY(uxs::is_formattable<double, char>::value);
STATIC_VERIFY(uxs::is_formattable<long double, char>::value);
STATIC_VERIFY(uxs::is_formattable<const void*, char>::value);
STATIC_VERIFY(uxs::is_formattable<uxs::guid, char>::value);
STATIC_VERIFY(!uxs::is_formattable<std::locale, char>::value);

STATIC_VERIFY(uxs::is_formattable<bool, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<char, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<wchar_t, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<const char*, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<const wchar_t*, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<std::string_view, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<std::wstring_view, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<std::string, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<std::wstring, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<std::basic_string_view<wchar_t, my_char_traits<wchar_t>>, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<std::basic_string<wchar_t, my_char_traits<wchar_t>>, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<std::int32_t, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<std::int64_t, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<std::uint32_t, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<std::uint64_t, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<float, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<double, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<long double, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<const void*, wchar_t>::value);
STATIC_VERIFY(uxs::is_formattable<uxs::guid, wchar_t>::value);
STATIC_VERIFY(!uxs::is_formattable<std::locale, wchar_t>::value);

STATIC_VERIFY(est::is_defined<uxs::detail::tuple_formatter<std::pair<int, int>, char>>::value);
STATIC_VERIFY(est::is_defined<uxs::detail::tuple_formatter<std::tuple<int, int, int>, char>>::value);
STATIC_VERIFY(!est::is_defined<uxs::detail::tuple_formatter<int, char>>::value);
STATIC_VERIFY(!est::is_defined<uxs::detail::tuple_formatter<std::vector<int>, char>>::value);

STATIC_VERIFY(uxs::format_kind<std::vector<int>, char>::value == uxs::range_format::sequence);
STATIC_VERIFY(uxs::format_kind<std::pair<int, int>, char>::value == uxs::range_format::disabled);
STATIC_VERIFY(uxs::format_kind<int, char>::value == uxs::range_format::disabled);
STATIC_VERIFY(uxs::format_kind<std::map<short, double>>::value == uxs::range_format::map);
STATIC_VERIFY(uxs::format_kind<std::set<short>>::value == uxs::range_format::set);
STATIC_VERIFY(uxs::format_kind<std::vector<short>>::value == uxs::range_format::sequence);

#if __cplusplus >= 201402L
STATIC_VERIFY(uxs::is_formattable_v<bool>);
STATIC_VERIFY(uxs::is_formattable_v<char>);
#endif

#if __cplusplus >= 202002L && defined(__cpp_concepts)
STATIC_VERIFY(uxs::formattable<bool>);
STATIC_VERIFY(uxs::formattable<char>);
#endif

namespace {

template<typename CharT>
bool str_equal(const CharT* lhs, std::string_view rhs) {
    std::size_t len = 0;
    for (const CharT* p = lhs; *p != '\0'; ++p, ++len) {}
    return len == rhs.size() && std::equal(rhs.begin(), rhs.end(), lhs);
}

ADD_TEST_CASE_2("", "string format") {
    struct grouping : std::numpunct<char> {
        char do_decimal_point() const override { return '_'; }
    };

    struct wgrouping : std::numpunct<wchar_t> {
        wchar_t do_decimal_point() const override { return L'_'; }
    };

    std::locale loc{std::locale::classic(), new grouping};
    std::locale wloc{std::locale::classic(), new wgrouping};

    VERIFY(uxs::format("The answer is {}.", 4.2) == "The answer is 4.2.");
    VERIFY(uxs::format(L"The answer is {}.", 4.2) == L"The answer is 4.2.");
    VERIFY(uxs::format(loc, "The answer is {:L}.", 4.2) == "The answer is 4_2.");
    VERIFY(uxs::format(wloc, L"The answer is {:L}.", 4.2) == L"The answer is 4_2.");

    char buf[256];
    wchar_t wbuf[256];
    int ibuf[245];

    *uxs::format_to(buf, "The answer is {}.", 4.2) = '\0';
    VERIFY(str_equal(buf, "The answer is 4.2."));
    *uxs::format_to(wbuf, "The answer is {}.", 4.2) = '\0';
    VERIFY(str_equal(wbuf, "The answer is 4.2."));

    *uxs::format_to(wbuf, L"The answer is {}.", 4.2) = '\0';
    VERIFY(str_equal(wbuf, "The answer is 4.2."));
    *uxs::format_to(ibuf, L"The answer is {}.", 4.2) = '\0';
    VERIFY(str_equal(ibuf, "The answer is 4.2."));

    *uxs::format_to(buf, loc, "The answer is {:L}.", 4.2) = '\0';
    VERIFY(str_equal(buf, "The answer is 4_2."));
    *uxs::format_to(wbuf, loc, "The answer is {:L}.", 4.2) = '\0';
    VERIFY(str_equal(wbuf, "The answer is 4_2."));

    *uxs::format_to(wbuf, wloc, L"The answer is {:L}.", 4.2) = '\0';
    VERIFY(str_equal(wbuf, "The answer is 4_2."));
    *uxs::format_to(ibuf, wloc, L"The answer is {:L}.", 4.2) = '\0';
    VERIFY(str_equal(ibuf, "The answer is 4_2."));

    const double pi = 3.14159265358979323846;

    {
        auto result = uxs::format_to_n(buf, 5, "{}", pi);
        *result.out = '\0';
        VERIFY(result.size == 17 && str_equal(buf, "3.141"));
    }
    {
        auto result = uxs::format_to_n(wbuf, 5, "{}", pi);
        *result.out = '\0';
        VERIFY(result.size == 17 && str_equal(wbuf, "3.141"));
    }

    {
        auto result = uxs::format_to_n(wbuf, 5, L"{}", pi);
        *result.out = '\0';
        VERIFY(result.size == 17 && str_equal(wbuf, "3.141"));
    }
    {
        auto result = uxs::format_to_n(ibuf, 5, L"{}", pi);
        *result.out = '\0';
        VERIFY(result.size == 17 && str_equal(ibuf, "3.141"));
    }

    {
        auto result = uxs::format_to_n(buf, 5, loc, "{:L}", pi);
        *result.out = '\0';
        VERIFY(result.size == 17 && str_equal(buf, "3_141"));
    }
    {
        auto result = uxs::format_to_n(wbuf, 5, loc, "{:L}", pi);
        *result.out = '\0';
        VERIFY(result.size == 17 && str_equal(wbuf, "3_141"));
    }

    {
        auto result = uxs::format_to_n(wbuf, 5, wloc, L"{:L}", pi);
        *result.out = '\0';
        VERIFY(result.size == 17 && str_equal(wbuf, "3_141"));
    }
    {
        auto result = uxs::format_to_n(ibuf, 5, wloc, L"{:L}", pi);
        *result.out = '\0';
        VERIFY(result.size == 17 && str_equal(ibuf, "3_141"));
    }

    {
        auto result = uxs::format_to_n(wbuf, 20, wloc, L"{:L}", pi);
        *result.out = '\0';
        VERIFY(result.size == 17 && str_equal(wbuf, "3_141592653589793"));
    }
    {
        auto result = uxs::format_to_n(ibuf, 20, wloc, L"{:L}", pi);
        *result.out = '\0';
        VERIFY(result.size == 17 && str_equal(ibuf, "3_141592653589793"));
    }

    uxs::oflatbuf ss;
    uxs::print(ss, "The answer is {}.", 4.2).flush();
    VERIFY(std::string_view(ss.data(), ss.size()) == "The answer is 4.2.");

    uxs::woflatbuf wss;
    uxs::print(wss, L"The answer is {}.", 4.2).flush();
    VERIFY(std::wstring_view(wss.data(), wss.size()) == L"The answer is 4.2.");

    ss.seek(0);
    ss.truncate();
    uxs::print(ss, loc, "The answer is {:L}.", 4.2).flush();
    VERIFY(std::string_view(ss.data(), ss.size()) == "The answer is 4_2.");

    wss.seek(0);
    wss.truncate();
    uxs::print(wss, wloc, L"The answer is {:L}.", 4.2).flush();
    VERIFY(std::wstring_view(wss.data(), wss.size()) == L"The answer is 4_2.");

    ss.seek(0);
    ss.truncate();
    uxs::println(ss, "The answer is {}.", 4.2);
    VERIFY(std::string_view(ss.data(), ss.size()) == "The answer is 4.2.\n");

    wss.seek(0);
    wss.truncate();
    uxs::println(wss, L"The answer is {}.", 4.2);
    VERIFY(std::wstring_view(wss.data(), wss.size()) == L"The answer is 4.2.\n");

    ss.seek(0);
    ss.truncate();
    uxs::println(ss, loc, "The answer is {:L}.", 4.2);
    VERIFY(std::string_view(ss.data(), ss.size()) == "The answer is 4_2.\n");

    wss.seek(0);
    wss.truncate();
    uxs::println(wss, wloc, L"The answer is {:L}.", 4.2);
    VERIFY(std::wstring_view(wss.data(), wss.size()) == L"The answer is 4_2.\n");

    VERIFY(uxs::format("{:.10f}:{:04}:{:+}:{}:{}:{}:%\n", 1.234, 42, 3.13, "str", (void*)1000, 'X') ==
           "1.2340000000:0042:+3.13:str:0x3e8:X:%\n");
}

ADD_TEST_CASE_2("", "string format") {
    VERIFY(uxs::format("abcdefghi") == "abcdefghi");
    VERIFY(uxs::format("{}abcdefghi", "A") == "Aabcdefghi");
    VERIFY(uxs::format("{}abcdefghi{}", "A", "B") == "AabcdefghiB");
    VERIFY(uxs::format("{}{}abcdefghi{}", "A", "C", "B") == "ACabcdefghiB");

    VERIFY(uxs::format("{}{}{}{}", "1", "2", "3", "4") == "1234");
    VERIFY(uxs::format("{:*>8}", 1) == "*******1");
    VERIFY(uxs::format("{:*>8.2f}", 2.34) == "****2.34");
    VERIFY(uxs::format("{:.2f}", 2.34) == "2.34");

    VERIFY(uxs::format("{3}{2}{1}{0}", "1", "2", "3", "4") == "4321");
    VERIFY(uxs::format("{2}{1}{1}{0}", "1", "2", "3") == "3221");
    VERIFY(uxs::format("{2:=^{1}.{0}f}", 3, 7, 1.23) == "=1.230=");

    const char* s1 = "world";
    char* ncs1 = const_cast<char*>("world");
    std::string_view s2 = "world";
    std::string s3 = "world";
    VERIFY(uxs::format("Hello, {}!", "world") == "Hello, world!");
    VERIFY(uxs::format("Hello, {}!", s1) == "Hello, world!");
    VERIFY(uxs::format("Hello, {}!", ncs1) == "Hello, world!");
    VERIFY(uxs::format("Hello, {}!", s2) == "Hello, world!");
    VERIFY(uxs::format("Hello, {}!", s3) == "Hello, world!");
    VERIFY(uxs::format("Hello, {}!", s3 + "123") == "Hello, world123!");
    VERIFY(uxs::format("Hello, {}!", (void*)1000) == "Hello, 0x3e8!");
    VERIFY(uxs::format("Hello, {}!", (const void*)1000) == "Hello, 0x3e8!");
    VERIFY(uxs::format("Hello, {}!", (const int*)1000) == "Hello, 0x3e8!");

    VERIFY(uxs::format("{:.^15}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82") ==
           "....\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82.....");
    VERIFY(uxs::format("{:.^15.6}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82") ==
           "....\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82.....");
    VERIFY(uxs::format("{:.^15.8}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82") ==
           "....\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82.....");
    VERIFY(uxs::format("{:.^15.4}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82") ==
           ".....\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2......");
    VERIFY(uxs::format("{:.^15.0}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82") == "...............");
    VERIFY(uxs::format("{:.6}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82") ==
           "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82");
    VERIFY(uxs::format("{:.4}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82") ==
           "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2");
    VERIFY(uxs::format("{:.0}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82") == "");
    VERIFY(uxs::format("{:2.4}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82") ==
           "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2");

    VERIFY(uxs::format("{:.^15}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82\xc0") ==
           "....\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82\xc0....");
    VERIFY(uxs::format("{:.^15.6}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82\xc0") ==
           "....\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82.....");
    VERIFY(uxs::format("{:.^15.7}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82\xc0") ==
           "....\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82\xc0....");
    VERIFY(uxs::format("{:.^15.8}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82\xc0") ==
           "....\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82\xc0....");

    {
        uxs::dynbuffer s;
        uxs::vformat_append(s, "{} {} {} {} {}", uxs::format_args::make(true, 'A', "hello", 100, 3.1415));
        VERIFY(std::string(s.data(), s.size()) == "true A hello 100 3.1415");
    }
    {
        std::string s;
        uxs::vformat_append(s, "{} {} {} {} {}", uxs::format_args::make(true, 'A', "hello", 100, 3.1415));
        VERIFY(s == "true A hello 100 3.1415");
    }
    {
        uxs::dynbuffer s;
        uxs::vformat_append(s, std::locale{}, "{} {} {} {} {}", uxs::format_args::make(true, 'A', "hello", 100, 3.1415));
        VERIFY(std::string(s.data(), s.size()) == "true A hello 100 3.1415");
    }
    {
        std::string s;
        uxs::vformat_append(s, std::locale{}, "{} {} {} {} {}", uxs::format_args::make(true, 'A', "hello", 100, 3.1415));
        VERIFY(s == "true A hello 100 3.1415");
    }

    {
        uxs::dynbuffer s;
        uxs::vformat_append(s, "{} {} {} {} {}", uxs::format_args::make(true, 'A', "hello", 100, 3.1415));
        VERIFY(std::string(s.data(), s.size()) == "true A hello 100 3.1415");
    }
    {
        std::string s;
        uxs::format_append(s, "{} {} {} {} {}", true, 'A', "hello", 100, 3.1415);
        VERIFY(s == "true A hello 100 3.1415");
    }
    {
        uxs::dynbuffer s;
        uxs::format_append(s, std::locale{}, "{} {} {} {} {}", true, 'A', "hello", 100, 3.1415);
        VERIFY(std::string(s.data(), s.size()) == "true A hello 100 3.1415");
    }
    {
        std::string s;
        uxs::format_append(s, std::locale{}, "{} {} {} {} {}", true, 'A', "hello", 100, 3.1415);
        VERIFY(s == "true A hello 100 3.1415");
    }
}

ADD_TEST_CASE_2("", "string format") {
    MUST_THROW(uxs::format(uxs::runtime_format{"{"}, 123));
    MUST_THROW(uxs::format(uxs::runtime_format{"}"}, 123));
    MUST_THROW(uxs::format(uxs::runtime_format{"}{"}, 123));

    // -- no type specifier
    VERIFY(uxs::format("{}", true) == "true");  // boolean
    VERIFY(uxs::format("{:L}", true) == "true");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:+}"}, true));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:-}"}, true));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:0}"}, true));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:#}"}, true));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3}"}, true));
    VERIFY(uxs::format("{}", 'A') == "A");  // character
    VERIFY(uxs::format("{:L}", 'A') == "A");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:+}"}, 'A'));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:-}"}, 'A'));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:0}"}, 'A'));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:#}"}, 'A'));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3}"}, 'A'));
    VERIFY(uxs::format("{}", 123) == "123");  // integer
    VERIFY(uxs::format("{:L}", 123) == "123");
    VERIFY(uxs::format("{:+}", 123) == "+123");
    VERIFY(uxs::format("{:-}", 123) == "123");
    VERIFY(uxs::format("{:0}", 123) == "123");
    VERIFY(uxs::format("{:#}", 123) == "123");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3}"}, 123));
    VERIFY(uxs::format("{}", 123U) == "123");  // unsigned integer
    VERIFY(uxs::format("{:L}", 123U) == "123");
    VERIFY(uxs::format("{:+}", 123U) == "+123");
    VERIFY(uxs::format("{:-}", 123U) == "123");
    VERIFY(uxs::format("{:0}", 123U) == "123");
    VERIFY(uxs::format("{:#}", 123U) == "123");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3}"}, 123U));
    VERIFY(uxs::format("{}", 123.) == "123");  // double
    VERIFY(uxs::format("{:L}", 123.) == "123");
    VERIFY(uxs::format("{:+}", 123.) == "+123");
    VERIFY(uxs::format("{:-}", 123.) == "123");
    VERIFY(uxs::format("{:0}", 123.) == "123");
    VERIFY(uxs::format("{:#}", 123.) == "123.");
    VERIFY(uxs::format("{:.3}", 123.) == "123");
    VERIFY(uxs::format("{}", reinterpret_cast<void*>(0x123)) == "0x123");  // pointer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:L}"}, reinterpret_cast<void*>(0x123)));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:+}"}, reinterpret_cast<void*>(0x123)));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:-}"}, reinterpret_cast<void*>(0x123)));
    VERIFY(uxs::format("{:0}", reinterpret_cast<void*>(0x123)) == "0x123");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:#}"}, reinterpret_cast<void*>(0x123)));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3}"}, reinterpret_cast<void*>(0x123)));
    VERIFY(uxs::format("{}", "hello") == "hello");  // string
    MUST_THROW(uxs::format(uxs::runtime_format{"{:L}"}, "hello"));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:+}"}, "hello"));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:-}"}, "hello"));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:0}"}, "hello"));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:#}"}, "hello"));
    VERIFY(uxs::format("{:.3}", "hello") == "hel");

    // -- integer specifier
    VERIFY(uxs::format("{:d}", true) == "1");  // boolean
    VERIFY(uxs::format("{:+d}", true) == "+1");
    VERIFY(uxs::format("{:-d}", true) == "1");
    VERIFY(uxs::format("{:0d}", true) == "1");
    VERIFY(uxs::format("{:#d}", true) == "1");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3d}"}, true));
    VERIFY(uxs::format("{:d}", 'A') == "65");  // character
    VERIFY(uxs::format("{:+d}", 'A') == "+65");
    VERIFY(uxs::format("{:-d}", 'A') == "65");
    VERIFY(uxs::format("{:0d}", 'A') == "65");
    VERIFY(uxs::format("{:#d}", 'A') == "65");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3d}"}, 'A'));
    VERIFY(uxs::format("{:d}", 123) == "123");  // integer
    VERIFY(uxs::format("{:+d}", 123) == "+123");
    VERIFY(uxs::format("{:-d}", 123) == "123");
    VERIFY(uxs::format("{:0d}", 123) == "123");
    VERIFY(uxs::format("{:#d}", 123) == "123");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3d}"}, 123));
    VERIFY(uxs::format("{:d}", 123U) == "123");  // unsigned integer
    VERIFY(uxs::format("{:+d}", 123U) == "+123");
    VERIFY(uxs::format("{:-d}", 123U) == "123");
    VERIFY(uxs::format("{:0d}", 123U) == "123");
    VERIFY(uxs::format("{:#d}", 123U) == "123");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3d}"}, 123U));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:d}"}, 123.));                            // double
    MUST_THROW(uxs::format(uxs::runtime_format{"{:d}"}, reinterpret_cast<void*>(0x123)));  // pointer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:d}"}, "hello"));                         // string

    // -- float specifier
    MUST_THROW(uxs::format(uxs::runtime_format{"{:f}"}, true));  // boolean
    MUST_THROW(uxs::format(uxs::runtime_format{"{:f}"}, 'A'));   // character
    MUST_THROW(uxs::format(uxs::runtime_format{"{:f}"}, 123));   // integer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:f}"}, 123U));  // unsigned integer
    VERIFY(uxs::format("{:f}", 123.) == "123.000000");           // double
    VERIFY(uxs::format("{:+f}", 123.) == "+123.000000");
    VERIFY(uxs::format("{:-f}", 123.) == "123.000000");
    VERIFY(uxs::format("{:0f}", 123.) == "123.000000");
    VERIFY(uxs::format("{:#f}", 123.) == "123.000000");
    VERIFY(uxs::format("{:.3f}", 123.) == "123.000");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:f}"}, reinterpret_cast<void*>(0x123)));  // pointer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:f}"}, "hello"));                         // string

    // -- character specifier
    MUST_THROW(uxs::format(uxs::runtime_format{"{:c}"}, true));  // boolean
    VERIFY(uxs::format("{:c}", 'A') == "A");                     // character
    MUST_THROW(uxs::format(uxs::runtime_format{"{:+c}"}, 'A'));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:-c}"}, 'A'));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:0c}"}, 'A'));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:#c}"}, 'A'));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3c}"}, 'A'));
    VERIFY(uxs::format("{:c}", 123) == "{");  // integer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:+c}"}, 123));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:-c}"}, 123));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:0c}"}, 123));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:#c}"}, 123));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3c}"}, 123));
    VERIFY(uxs::format("{:c}", 123U) == "{");  // unsigned integer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:+c}"}, 123U));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:-c}"}, 123U));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:0c}"}, 123U));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:#c}"}, 123U));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3c}"}, 123U));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:c}"}, 123.));                            // double
    MUST_THROW(uxs::format(uxs::runtime_format{"{:c}"}, reinterpret_cast<void*>(0x123)));  // pointer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:c}"}, "hello"));                         // string

    // -- pointer specifier
    MUST_THROW(uxs::format(uxs::runtime_format{"{:p}"}, true));              // boolean
    MUST_THROW(uxs::format(uxs::runtime_format{"{:p}"}, 'A'));               // character
    MUST_THROW(uxs::format(uxs::runtime_format{"{:p}"}, 123));               // integer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:p}"}, 123U));              // unsigned integer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:p}"}, 123.));              // double
    VERIFY(uxs::format("{:p}", reinterpret_cast<void*>(0x123)) == "0x123");  // pointer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:+p}"}, reinterpret_cast<void*>(0x123)));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:-p}"}, reinterpret_cast<void*>(0x123)));
    VERIFY(uxs::format("{:0p}", reinterpret_cast<void*>(0x123)) == "0x123");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:#p}"}, reinterpret_cast<void*>(0x123)));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3p}"}, reinterpret_cast<void*>(0x123)));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:p}"}, "hello"));  // string

    // -- string specifier
    VERIFY(uxs::format("{:s}", true) == "true");  // boolean
    MUST_THROW(uxs::format(uxs::runtime_format{"{:+s}"}, true));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:-s}"}, true));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:0s}"}, true));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:#s}"}, true));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:.3s}"}, true));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:s}"}, 'A'));                             // character
    MUST_THROW(uxs::format(uxs::runtime_format{"{:s}"}, 123));                             // integer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:s}"}, 123U));                            // unsigned integer
    MUST_THROW(uxs::format(uxs::runtime_format{"{:s}"}, 123.));                            // double
    MUST_THROW(uxs::format(uxs::runtime_format{"{:s}"}, reinterpret_cast<void*>(0x123)));  // pointer
    VERIFY(uxs::format("{:s}", "hello") == "hello");                                       // string
    MUST_THROW(uxs::format(uxs::runtime_format{"{:+s}"}, "hello"));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:-s}"}, "hello"));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:0s}"}, "hello"));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:#s}"}, "hello"));
    VERIFY(uxs::format("{:.3s}", "hello") == "hel");

    VERIFY(uxs::format(L"{}", 'A') == L"A");
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:+}"}, 'A'));
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:0}"}, 'A'));
    VERIFY(uxs::format(L"{}", L'A') == L"A");
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:+}"}, L'A'));
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:0}"}, L'A'));
    VERIFY(uxs::format(L"{}", L"hello") == L"hello");
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:+}"}, L"hello"));
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:0}"}, L"hello"));
    VERIFY(uxs::format(L"{:c}", 123) == L"{");
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:+c}"}, 123));
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:0c}"}, 123));

    VERIFY(uxs::format(L"{:c}", 'A') == L"A");
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:+c}"}, 'A'));
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:0c}"}, 'A'));
    VERIFY(uxs::format(L"{:c}", L'A') == L"A");
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:+c}"}, L'A'));
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:0c}"}, L'A'));
    VERIFY(uxs::format(L"{:s}", L"hello") == L"hello");
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:+s}"}, L"hello"));
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:0s}"}, L"hello"));

    MUST_THROW(uxs::format(uxs::runtime_format{"{:c}"}, 0x200000));
    MUST_THROW(uxs::format(uxs::wruntime_format{L"{:c}"}, 0x200000));

    VERIFY(uxs::to_string<wchar_t>(123.4556) == L"123.4556");
    VERIFY(uxs::format(L"{} {} {}", 123.4556, L"aaa", 567) == L"123.4556 aaa 567");

    MUST_THROW(uxs::format(uxs::runtime_format{"{"}));
}

ADD_TEST_CASE_2("", "string format") {
    uxs::guid id(0x17364152, 0x36b4, 0x4b3e, 0x81, 0xba, 0x5e, 0x79, 0xa6, 0x81, 0xba, 0xee);
    VERIFY(uxs::format("{}", id) == "{17364152-36b4-4b3e-81ba-5e79a681baee}");
    VERIFY(uxs::format("{:=^42}", id) == "=={17364152-36b4-4b3e-81ba-5e79a681baee}==");
    VERIFY(uxs::format("{:=^42x}", id) == "=={17364152-36b4-4b3e-81ba-5e79a681baee}==");
    VERIFY(uxs::format("{:=^42X}", id) == "=={17364152-36B4-4B3E-81BA-5E79A681BAEE}==");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:=^+42}"}, id));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:=^+42b}"}, id));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:=^+42f}"}, id));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:=^+42s}"}, id));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:=^+42n}"}, id));
    MUST_THROW(uxs::format(uxs::runtime_format{"{:=^042}"}, id));
}

ADD_TEST_CASE_2("", "string format") {
    {
        char c = 120;
        VERIFY(uxs::format("{:6}", 42) == "    42");
        VERIFY(uxs::format("{:6}", 'x') == "x     ");
        VERIFY(uxs::format("{:*<6}", 'x') == "x*****");
        VERIFY(uxs::format("{:*>6}", 'x') == "*****x");
        VERIFY(uxs::format("{:*^6}", 'x') == "**x***");
        VERIFY(uxs::format("{:6d}", c) == "   120");
        VERIFY(uxs::format("{:6}", true) == "true  ");
    }
    {
        double inf = std::numeric_limits<double>::infinity();
        double nan = std::numeric_limits<double>::quiet_NaN();
        VERIFY(uxs::format("{0:},{0:+},{0:-},{0: }", 1) == "1,+1,1, 1");
        VERIFY(uxs::format("{0:},{0:+},{0:-},{0: }", -1) == "-1,-1,-1,-1");
        VERIFY(uxs::format("{0:},{0:+},{0:-},{0: }", inf) == "inf,+inf,inf, inf");
        VERIFY(uxs::format("{0:},{0:+},{0:-},{0: }", nan) == "nan,+nan,nan, nan");
    }
    {
        char c = 120;
        VERIFY(uxs::format("{:+06d}", c) == "+00120");
        VERIFY(uxs::format("{:#06x}", 0xa) == "0x000a");
        VERIFY(uxs::format("{:<06}", -42) == "-42   ");
    }
    {
        float pi = 3.14F;
        VERIFY(uxs::format("{:10f}", pi) == "  3.140000");
        VERIFY(uxs::format("{:{}f}", pi, 10) == "  3.140000");
        VERIFY(uxs::format("{:.5f}", pi) == "3.14000");
        VERIFY(uxs::format("{:.{}f}", pi, 5) == "3.14000");
        VERIFY(uxs::format("{:10.5f}", pi) == "   3.14000");
        VERIFY(uxs::format("{:{}.{}f}", pi, 10, 5) == "   3.14000");
        MUST_THROW(uxs::format(uxs::runtime_format{"{:{}f}"}, pi, 10.0));
        MUST_THROW(uxs::format(uxs::runtime_format{"{:{}f}"}, pi, -10));
        MUST_THROW(uxs::format(uxs::runtime_format{"{:.{}f}"}, pi, 5.0));
    }

    VERIFY(uxs::format("{}", nullptr) == "0x0");
    VERIFY(uxs::format("{:6}", nullptr) == "   0x0");
    VERIFY(uxs::format("{:6}", reinterpret_cast<void*>(1)) == "   0x1");
    VERIFY(uxs::format("{:6}", std::numeric_limits<double>::quiet_NaN()) == "   nan");
    VERIFY(uxs::format("{:6f}", std::numeric_limits<double>::quiet_NaN()) == "   nan");
    VERIFY(uxs::format("{:06f}", std::numeric_limits<double>::quiet_NaN()) == "   nan");
    VERIFY(uxs::format("{:6}", std::numeric_limits<double>::infinity()) == "   inf");
    VERIFY(uxs::format("{:<6}", std::numeric_limits<double>::infinity()) == "inf   ");
    VERIFY(uxs::format("{:^6}", std::numeric_limits<double>::infinity()) == " inf  ");
    VERIFY(uxs::format("{:>6}", std::numeric_limits<double>::infinity()) == "   inf");
    VERIFY(uxs::format("{:6e}", std::numeric_limits<double>::infinity()) == "   inf");
    VERIFY(uxs::format("{:06e}", std::numeric_limits<double>::infinity()) == "   inf");
    VERIFY(uxs::format("{:<06e}", std::numeric_limits<double>::infinity()) == "inf   ");
    VERIFY(uxs::format("{:^06e}", std::numeric_limits<double>::infinity()) == " inf  ");
    VERIFY(uxs::format("{:>06e}", std::numeric_limits<double>::infinity()) == "   inf");
    VERIFY(uxs::format("{:6}", true) == "true  ");
    VERIFY(uxs::format("{:10}", "hello") == "hello     ");
}

ADD_TEST_CASE_2("", "string format") {
    struct grouping : std::numpunct<char> {
        char do_decimal_point() const override { return ','; }
        char do_thousands_sep() const override { return '\''; }
        std::string do_grouping() const override { return "\1\2\3"; }
    };

    std::locale loc{std::locale::classic(), new grouping};

    VERIFY(uxs::format(loc, "{:#Lb}", -25510) == "-0b110'001'110'100'11'0");
    VERIFY(uxs::format(loc, "{:#Lo}", -1452346510) == "-012'644'206'21'6");
    VERIFY(uxs::format(loc, "{:#Lx}", -1452346510) == "-0x56'910'c8'e");
    VERIFY(uxs::format(loc, "{:#017Lx}", -1452346510) == "-0x00056'910'c8'e");
    VERIFY(uxs::format(loc, "{:L}", 1452346510U) == "1'452'346'51'0");
    VERIFY(uxs::format(loc, "{:L}", -1452346510) == "-1'452'346'51'0");
    VERIFY(uxs::format(loc, "{:020L}", -1452346510) == "-000001'452'346'51'0");
    VERIFY(uxs::format(loc, "{:Lf}", 1452346510.0) == "1'452'346'51'0,000000");
}

ADD_TEST_CASE_2("", "string format") {
    auto p = std::make_pair<short, double>(3, 3.1415);
    VERIFY(uxs::format("{}", p) == "(3, 3.1415)");
    VERIFY(uxs::format("{:n}", p) == "3, 3.1415");
    VERIFY(uxs::format("{:m}", p) == "3: 3.1415");
    VERIFY(uxs::format("{:=^15}", p) == "==(3, 3.1415)==");
    VERIFY(uxs::format("{:=<15}", p) == "(3, 3.1415)====");
    VERIFY(uxs::format("{:=>15}", p) == "====(3, 3.1415)");
    VERIFY(uxs::format("{:=>7}", p) == "(3, 3.1415)");
    VERIFY(uxs::format("{:15}", p) == "(3, 3.1415)    ");

    std::map<short, double> m = {{3, 3.1415}, {4, 4.1415}, {5, 5.1415}};
    std::set<short> s = {3, 4, 5};
    std::vector<short> v = {3, 4, 5};
    std::vector<std::pair<short, double>> vp = {{3, 3.1415}, {4, 4.1415}, {5, 5.1415}};
    VERIFY(uxs::format("{}", m) == "{3: 3.1415, 4: 4.1415, 5: 5.1415}");
    VERIFY(uxs::format("{}", s) == "{3, 4, 5}");
    VERIFY(uxs::format("{}", v) == "[3, 4, 5]");
    VERIFY(uxs::format("{}", vp) == "[(3, 3.1415), (4, 4.1415), (5, 5.1415)]");
    VERIFY(uxs::format("{:m}", m) == "{3: 3.1415, 4: 4.1415, 5: 5.1415}");
    VERIFY(uxs::format("{:nm}", m) == "3: 3.1415, 4: 4.1415, 5: 5.1415");
    VERIFY(uxs::format("{:m}", vp) == "{3: 3.1415, 4: 4.1415, 5: 5.1415}");
    VERIFY(uxs::format("{:nm}", vp) == "3: 3.1415, 4: 4.1415, 5: 5.1415");

    MUST_THROW(uxs::format(uxs::runtime_format{"{:m}"}, v));

    std::vector<char> str2({'H', 'e', 'l', 'l', 'o'});
    VERIFY(uxs::format("{:s}", str2) == "Hello");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:s}"}, v));

    VERIFY(uxs::format("{:10.3?}", "hello") == "\"he       ");
    VERIFY(uxs::format("{:10.3?}", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82") == "\"\xd0\x9f\xd1\x80       ");

    VERIFY(uxs::format("{:.^15}", std::make_tuple("\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82")) ==
           "..(\"\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82\")...");

    str2 = {'\xd0', '\x9f', '\xd1', '\x80', '\xd0', '\xb8', '\xd0', '\xb2', '\xd0', '\xb5', '\xd1', '\x82'};
    VERIFY(uxs::format("{:10?s}", str2) == "\"\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82\"  ");
    VERIFY(uxs::format("{:10.3?s}", str2) == "\"\xd0\x9f\xd1\x80       ");

    auto t = std::make_tuple<short, double, char>(3, 3.1415, 'A');
    VERIFY(uxs::format("{}", t) == "(3, 3.1415, 'A')");
    MUST_THROW(uxs::format(uxs::runtime_format{"{:m}"}, t));

    VERIFY(uxs::format("{::#5x:+010.2E}", p) == "(  0x3, +03.14E+00)");

    std::array<int, 4> ints{12, 10, 15, 14};

    VERIFY(uxs::format("{}", ints) == "[12, 10, 15, 14]");
    VERIFY(uxs::format("{::X}", ints) == "[C, A, F, E]");
    VERIFY(uxs::format("{:n:_^4}", ints) == "_12_, _10_, _15_, _14_");

    std::array<std::pair<char, int>, 3> char_pairs{std::make_pair('A', 5), std::make_pair('B', 10),
                                                   std::make_pair('C', 12)};

    VERIFY(uxs::format("{}", char_pairs) == "[('A', 5), ('B', 10), ('C', 12)]");
    VERIFY(uxs::format("{:m}", char_pairs) == "{'A': 5, 'B': 10, 'C': 12}");

    std::array<char, 4> star{'S', 'T', 'A', 'R'};

    VERIFY(uxs::format("{}", star) == "['S', 'T', 'A', 'R']");
    VERIFY(uxs::format("{:s}", star) == "STAR");
    VERIFY(uxs::format("{:?s}", star) == "\"STAR\"");

    std::list<char> star_list{'S', 'T', 'A', 'R'};

    VERIFY(uxs::format("{}", star_list) == "['S', 'T', 'A', 'R']");
    VERIFY(uxs::format("{:s}", star_list) == "STAR");
    VERIFY(uxs::format(L"{:s}", star_list) == L"STAR");
    VERIFY(uxs::format("{:?s}", star_list) == "\"STAR\"");

    std::list<char> star_list2{'\xE4', '\xB8', '\x8B', '\xE5', '\x8D', '\x88', '\xE5', '\xA5', '\xBD'};

    VERIFY(uxs::format(L"{:s}", star_list2) == L"\x4e0b\x5348\x597d");

    VERIFY(uxs::format(L"{:s}", "\xE4\xB8\x8B\xE5\x8D\x88\xE5\xA5\xBD") == L"\x4e0b\x5348\x597d");
    VERIFY(uxs::format("{}", L"\x4e0b\x5348\x597d") == "\xE4\xB8\x8B\xE5\x8D\x88\xE5\xA5\xBD");
    VERIFY(uxs::format("{:s}", L"\x4e0b\x5348\x597d") == "\xE4\xB8\x8B\xE5\x8D\x88\xE5\xA5\xBD");

    VERIFY(uxs::format(L"{}", std::string_view{"\xE4\xB8\x8B\xE5\x8D\x88\xE5\xA5\xBD"}) == L"\x4e0b\x5348\x597d");
    VERIFY(uxs::format("{}", std::wstring_view{L"\x4e0b\x5348\x597d"}) == "\xE4\xB8\x8B\xE5\x8D\x88\xE5\xA5\xBD");
    VERIFY(uxs::format(L"{:s}", std::string_view{"\xE4\xB8\x8B\xE5\x8D\x88\xE5\xA5\xBD"}) == L"\x4e0b\x5348\x597d");
    VERIFY(uxs::format("{:s}", std::wstring_view{L"\x4e0b\x5348\x597d"}) == "\xE4\xB8\x8B\xE5\x8D\x88\xE5\xA5\xBD");
}

ADD_TEST_CASE_2("", "string format") {
    VERIFY(uxs::format("{}", est::optional<int>(est::nullopt)) == "nullopt");
    VERIFY(uxs::format("{:4}", est::make_optional(10)) == "  10");
    VERIFY(uxs::format("{:^5}", est::make_optional("AAA")) == " AAA ");
}

#if __cplusplus >= 201703L && UXS_HAS_INCLUDE(<filesystem>)
ADD_TEST_CASE_2("", "string format") {  // filesystem
    std::filesystem::path p = std::filesystem::current_path();
    VERIFY(uxs::format("{}", p) == uxs::utf_string_adapter<char>{}(p.native()));
    VERIFY(uxs::format("{:g}", p) ==
           uxs::utf_string_adapter<char>{}(p.generic_string<std::filesystem::path::value_type>()));
}
#endif

#if __cplusplus >= 202002L && UXS_HAS_INCLUDE(<chrono>) && UXS_HAS_INCLUDE(<format>)
ADD_TEST_CASE_2("", "string format") {  // year
    using namespace std::chrono;

    static constexpr std::array<int, 13> year_list = {-9900, -2001, -101, -100, -99,  -1,  0,
                                                      1,     99,    100,  101,  1001, 9999};

    static constexpr std::array<const char*, 13> century_list = {"-99", "-21", "-02", "-01", "-01", "-01", "00",
                                                                 "00",  "00",  "01",  "01",  "10",  "99"};

    static constexpr std::array<const char*, 13> year_yy_list = {"00", "01", "01", "00", "99", "01", "00",
                                                                 "01", "99", "00", "01", "01", "99"};

    static constexpr std::array<const char*, 13> year_yyyy_list = {
        "-9900", "-2001", "-0101", "-0100", "-0099", "-0001", "0000", "0001", "0099", "0100", "0101", "1001", "9999"};

    for (unsigned i = 0; i < year_list.size(); ++i) {
        // century
        VERIFY(uxs::format("{:%C}", year{year_list[i]}) == century_list[i]);
        bool compare_century = true;
#    if defined(_LIBCPP_VERSION)
        if (year_list[i] < 0) { compare_century = false; }
#    endif
        if (compare_century) {
            VERIFY(uxs::format("{:%C}", year{year_list[i]}) == std::format("{:%C}", year{year_list[i]}));
        }
        // year yy
        VERIFY(uxs::format("{:%y}", year{year_list[i]}) == year_yy_list[i]);
        VERIFY(uxs::format("{:%y}", year{year_list[i]}) == std::format("{:%y}", year{year_list[i]}));
        // year yyyy
        VERIFY(uxs::format("{:%Y}", year{year_list[i]}) == year_yyyy_list[i]);
        VERIFY(uxs::format("{:%Y}", year{year_list[i]}) == std::format("{:%Y}", year{year_list[i]}));
        // default
        VERIFY(uxs::format("{}", year{year_list[i]}) == year_yyyy_list[i]);
        VERIFY(uxs::format("{}", year{year_list[i]}) == std::format("{}", year{year_list[i]}));
    }

    // localized
    VERIFY(uxs::format("{:%EY}", year{101}) == std::format("{:%EY}", year{101}));
    VERIFY(uxs::format("{:%EY}", year{1001}) == std::format("{:%EY}", year{1001}));
    VERIFY(uxs::format("{:%EY}", year{3001}) == std::format("{:%EY}", year{3001}));
}

ADD_TEST_CASE_2("", "string format") {  // month
    using namespace std::chrono;

    static constexpr std::array<month, 12> month_list = {January, February, March,     April,   May,      June,
                                                         July,    August,   September, October, November, December};

    static constexpr std::array<const char*, 12> brief_name_list = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                                                    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

    static constexpr std::array<const char*, 12> full_name_list = {"January",   "February", "March",    "April",
                                                                   "May",       "June",     "July",     "August",
                                                                   "September", "October",  "November", "December"};

    static constexpr std::array<const char*, 12> mm_list = {"01", "02", "03", "04", "05", "06",
                                                            "07", "08", "09", "10", "11", "12"};

    for (unsigned i = 0; i < month_list.size(); ++i) {
        // month brief
        VERIFY(uxs::format("{:%b}", month_list[i]) == brief_name_list[i]);
        VERIFY(uxs::format("{:%h}", month_list[i]) == brief_name_list[i]);
        VERIFY(uxs::format("{:%b}", month_list[i]) == std::format("{:%b}", month_list[i]));
        VERIFY(uxs::format("{:L%b}", month_list[i]) == std::format("{:L%b}", month_list[i]));
        // month full
        VERIFY(uxs::format("{:%B}", month_list[i]) == full_name_list[i]);
        VERIFY(uxs::format("{:%B}", month_list[i]) == std::format("{:%B}", month_list[i]));
        VERIFY(uxs::format("{:L%B}", month_list[i]) == std::format("{:L%B}", month_list[i]));
        // month mm
        VERIFY(uxs::format("{:%m}", month_list[i]) == mm_list[i]);
        VERIFY(uxs::format("{:%m}", month_list[i]) == std::format("{:%m}", month_list[i]));
        VERIFY(uxs::format("{:%Om}", month_list[i]) == std::format("{:%Om}", month_list[i]));
        // default
        VERIFY(uxs::format("{}", month_list[i]) == std::format("{}", month_list[i]));
    }

    VERIFY(uxs::format("{:%m}", month{0}) == std::format("{:%m}", month{0}));
    VERIFY(uxs::format("{:%m}", month{14}) == std::format("{:%m}", month{14}));

    VERIFY(uxs::format("{}", month{0}) == std::format("{}", month{0}));
    VERIFY(uxs::format("{}", month{14}) == std::format("{}", month{14}));

    MUST_THROW(uxs::format("{:%b}", month{0}));
    MUST_THROW(uxs::format("{:%B}", month{0}));
    MUST_THROW(uxs::format("{:%b}", month{13}));
    MUST_THROW(uxs::format("{:%B}", month{13}));
}

ADD_TEST_CASE_2("", "string format") {  // day
    using namespace std::chrono;

    static constexpr std::array<unsigned, 8> day_list = {0, 1, 9, 11, 30, 31, 40, 99};
    static constexpr std::array<const char*, 8> day_dd_list = {"00", "01", "09", "11", "30", "31", "40", "99"};
    static constexpr std::array<const char*, 8> day_ee_list = {" 0", " 1", " 9", "11", "30", "31", "40", "99"};

    // day
    for (unsigned i = 0; i < day_list.size(); ++i) {
        // zeroed
        VERIFY(uxs::format("{:%d}", day{day_list[i]}) == day_dd_list[i]);
        VERIFY(uxs::format("{:%d}", day{day_list[i]}) == std::format("{:%d}", day{day_list[i]}));
        // spaces
        VERIFY(uxs::format("{:%e}", day{day_list[i]}) == day_ee_list[i]);
        VERIFY(uxs::format("{:%e}", day{day_list[i]}) == std::format("{:%e}", day{day_list[i]}));
        // default
        VERIFY(uxs::format("{}", day{day_list[i]}) == std::format("{}", day{day_list[i]}));
    }

    VERIFY(uxs::format("{:%Od}", day{7}) == std::format("{:%Od}", day{7}));
}

ADD_TEST_CASE_2("", "string format") {  // weekday
    using namespace std::chrono;

    static constexpr std::array<weekday, 7> weekday_list = {Sunday,   Monday, Tuesday, Wednesday,
                                                            Thursday, Friday, Saturday};

    static constexpr std::array<const char*, 7> brief_name_list = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

    static constexpr std::array<const char*, 7> full_name_list = {"Sunday",   "Monday", "Tuesday", "Wednesday",
                                                                  "Thursday", "Friday", "Saturday"};

    static constexpr std::array<const char*, 8> mm_list = {"0", "1", "2", "3", "4", "5", "6", "7"};

    for (unsigned i = 0; i < weekday_list.size(); ++i) {
        // weekday brief
        VERIFY(uxs::format("{:%a}", weekday_list[i]) == brief_name_list[i]);
        VERIFY(uxs::format("{:%a}", weekday_list[i]) == std::format("{:%a}", weekday_list[i]));
        VERIFY(uxs::format("{:L%a}", weekday_list[i]) == std::format("{:L%a}", weekday_list[i]));
        // weekday full
        VERIFY(uxs::format("{:%A}", weekday_list[i]) == full_name_list[i]);
        VERIFY(uxs::format("{:%A}", weekday_list[i]) == std::format("{:%A}", weekday_list[i]));
        VERIFY(uxs::format("{:L%A}", weekday_list[i]) == std::format("{:L%A}", weekday_list[i]));
        // weekday mm
        VERIFY(uxs::format("{:%u}", weekday_list[i]) == mm_list[i > 0 ? i : 7]);
        VERIFY(uxs::format("{:%w}", weekday_list[i]) == mm_list[i]);
        VERIFY(uxs::format("{:%w}", weekday_list[i]) == std::format("{:%w}", weekday_list[i]));
        VERIFY(uxs::format("{:%Ow}", weekday_list[i]) == std::format("{:%Ow}", weekday_list[i]));
        // default
        VERIFY(uxs::format("{}", weekday_list[i]) == std::format("{}", weekday_list[i]));
    }

    VERIFY(uxs::format("{}", weekday{8}) == std::format("{}", weekday{8}));
    VERIFY(uxs::format("{}", weekday{100}) == std::format("{}", weekday{100}));

    VERIFY(uxs::format("{}", weekday_indexed{weekday{3}, 2}) == std::format("{}", weekday_indexed{weekday{3}, 2}));
    VERIFY(uxs::format("{:%a}", weekday_indexed{weekday{3}, 2}) == std::format("{:%a}", weekday_indexed{weekday{3}, 2}));
    VERIFY(uxs::format("{}", weekday_indexed{weekday{8}, 2}) == std::format("{}", weekday_indexed{weekday{8}, 2}));
    VERIFY(uxs::format("{}", weekday_indexed{weekday{100}, 2}) == std::format("{}", weekday_indexed{weekday{100}, 2}));
    VERIFY(uxs::format("{}", weekday_indexed{weekday{3}, 10}) == std::format("{}", weekday_indexed{weekday{3}, 10}));

    VERIFY(uxs::format("{}", weekday_last{weekday{3}}) == std::format("{}", weekday_last{weekday{3}}));
    VERIFY(uxs::format("{}", weekday_last{weekday{8}}) == std::format("{}", weekday_last{weekday{8}}));
    VERIFY(uxs::format("{}", weekday_last{weekday{100}}) == std::format("{}", weekday_last{weekday{100}}));

    MUST_THROW(uxs::format("{:%a}", weekday{8}));
    MUST_THROW(uxs::format("{:%A}", weekday{8}));
    MUST_THROW(uxs::format("{:%u}", weekday{8}));
    MUST_THROW(uxs::format("{:%w}", weekday{8}));
}

ADD_TEST_CASE_2("", "string format") {  // combined
    using namespace std::chrono;
    using namespace std::chrono_literals;

    VERIFY(uxs::format("{}", month_day{July, 8d}) == std::format("{}", month_day{July, 8d}));
    VERIFY(uxs::format("{}", month_day{month{14}, 40d}) == std::format("{}", month_day{month{14}, 40d}));

    static constexpr std::array<month, 12> month_list = {January, February, March,     April,   May,      June,
                                                         July,    August,   September, October, November, December};

    VERIFY(uxs::format("{}", month_day_last{July}) == std::format("{}", month_day_last{July}));
#    if !defined(__GLIBCXX__) && !defined(_LIBCPP_VERSION)
    for (const auto& m : month_list) {
        if (m != February) {
            VERIFY(uxs::format("{:%d}", month_day_last{m}) == std::format("{:%d}", month_day_last{m}));
        }
    }
#    endif
    VERIFY(uxs::format("{}", month_day_last{month{14}}) == std::format("{}", month_day_last{month{14}}));

    VERIFY(uxs::format("{}", month_weekday{July, weekday_indexed{weekday{3}, 2}}) ==
           std::format("{}", month_weekday{July, weekday_indexed{weekday{3}, 2}}));
#    if !defined(_LIBCPP_VERSION)
    VERIFY(uxs::format("{}", month_weekday_last{July, weekday_last{weekday{3}}}) ==
           std::format("{}", month_weekday_last{July, weekday_last{weekday{3}}}));
#    endif

    VERIFY(uxs::format("{}", year_month{1982y, July}) == std::format("{}", year_month{1982y, July}));
    VERIFY(uxs::format("{}", year_month{1983y, month{14}}) == std::format("{}", year_month{1983y, month{14}}));

    VERIFY(uxs::format("{}", year_month_day_last{1982y, month_day_last{July}}) ==
           std::format("{}", year_month_day_last{1982y, month_day_last{July}}));
    for (const auto& m : month_list) {
        VERIFY(uxs::format("{:%d}", year_month_day_last{1982y, month_day_last{m}}) ==
               std::format("{:%d}", year_month_day_last{1982y, month_day_last{m}}));
    }
    VERIFY(uxs::format("{}", year_month_day_last{1982y, month_day_last{month{14}}}) ==
           std::format("{}", year_month_day_last{1982y, month_day_last{month{14}}}));

    VERIFY(uxs::format("{}", year_month_weekday{1982y, July, weekday_indexed{weekday{3}, 2}}) ==
           std::format("{}", year_month_weekday{1982y, July, weekday_indexed{weekday{3}, 2}}));
    VERIFY(uxs::format("{}", year_month_weekday_last{1982y, July, weekday_last{weekday{3}}}) ==
           std::format("{}", year_month_weekday_last{1982y, July, weekday_last{weekday{3}}}));
}

ADD_TEST_CASE_2("", "string format") {  // hours
    using namespace std::chrono;
    using namespace std::chrono_literals;

    static constexpr std::array<int, 14> hours_list = {-99, -12, -2, 0, 1, 2, 10, 11, 12, 13, 14, 23, 24, 99};
    static constexpr std::array<const char*, 14> hours_hh_list = {"-99", "-12", "-02", "00", "01", "02", "10",
                                                                  "11",  "12",  "13",  "14", "23", "24", "99"};
    static constexpr std::array<const char*, 14> hours_hh_12_list = {"",   "",   "",   "12", "01", "02", "10",
                                                                     "11", "12", "01", "02", "11", "",   ""};

    for (unsigned i = 0; i < hours_list.size(); ++i) {
        // 24-based
        VERIFY(uxs::format("{:%H}", hours{hours_list[i]}) == hours_hh_list[i]);
        bool check_hours = true;
#    if defined(_LIBCPP_VERSION)
        if (hours_list[i] < 0 || hours_list[i] >= 24) { check_hours = false; }
#    endif
        if (check_hours) {
            VERIFY(uxs::format("{:%H}", hours{hours_list[i]}) == std::format("{:%H}", hours{hours_list[i]}));
        }
        // 12-based
        if (hours_list[i] >= 0 && hours_list[i] < 24) {
            VERIFY(uxs::format("{:%I}", hours{hours_list[i]}) == hours_hh_12_list[i]);
            VERIFY(uxs::format("{:%I}", hours{hours_list[i]}) == std::format("{:%I}", hours{hours_list[i]}));
            // AM/PM
            VERIFY(uxs::format("{:%p}", hours{hours_list[i]}) == (hours_list[i] < 12 ? "AM" : "PM"));
            VERIFY(uxs::format("{:%p}", hours{hours_list[i]}) == std::format("{:%p}", hours{hours_list[i]}));
        }
    }
}

ADD_TEST_CASE_2("", "string format") {  // minutes
    using namespace std::chrono;

    static constexpr std::array<int, 4> minutes_list = {0, 6, 23, 45};
    static constexpr std::array<const char*, 4> minutes_mm_list = {"00", "06", "23", "45"};

    for (unsigned i = 0; i < minutes_list.size(); ++i) {
        VERIFY(uxs::format("{:%M}", minutes{minutes_list[i]}) == minutes_mm_list[i]);
        VERIFY(uxs::format("{:%M}", minutes{minutes_list[i]}) == std::format("{:%M}", minutes{minutes_list[i]}));
    }
}

ADD_TEST_CASE_2("", "string format") {  // seconds
    using namespace std::chrono;

    static constexpr std::array<int, 4> seconds_list = {0, 6, 23, 45};
    static constexpr std::array<const char*, 4> seconds_ss_list = {"00", "06", "23", "45"};

    for (unsigned i = 0; i < seconds_list.size(); ++i) {
        VERIFY(uxs::format("{:%S}", seconds{seconds_list[i]}) == seconds_ss_list[i]);
        VERIFY(uxs::format("{:%S}", seconds{seconds_list[i]}) == std::format("{:%S}", seconds{seconds_list[i]}));
    }

#    if !defined(_LIBCPP_VERSION)
    VERIFY(uxs::format("{:%T}", hh_mm_ss{seconds{23475765}}) == std::format("{:%T}", hh_mm_ss{seconds{23475765}}));
    VERIFY(uxs::format("{:%T}", hh_mm_ss{seconds{-23475765}}) == std::format("{:%T}", hh_mm_ss{seconds{-23475765}}));
    VERIFY(uxs::format("{:%T}", hh_mm_ss{milliseconds{23475765}}) ==
           std::format("{:%T}", hh_mm_ss{milliseconds{23475765}}));
    VERIFY(uxs::format("{:%T}", hh_mm_ss{milliseconds{-23475765}}) ==
           std::format("{:%T}", hh_mm_ss{milliseconds{-23475765}}));
    VERIFY(uxs::format("{:%T}", milliseconds{23475765}) == std::format("{:%T}", milliseconds{23475765}));
    VERIFY(uxs::format("{:%T}", milliseconds{-23475765}) == std::format("{:%T}", milliseconds{-23475765}));
    VERIFY(uxs::format("{:%S}", milliseconds{23475765}) == std::format("{:%S}", milliseconds{23475765}));
    VERIFY(uxs::format("{:%S}", milliseconds{-23475765}) == std::format("{:%S}", milliseconds{-23475765}));
    VERIFY(uxs::format("{:%S}", milliseconds{1}) == std::format("{:%S}", milliseconds{1}));
    VERIFY(uxs::format("{:%S}", milliseconds{-1}) == std::format("{:%S}", milliseconds{-1}));
    VERIFY(uxs::format("{:%OS}", milliseconds{-23475765}) == std::format("{:%OS}", milliseconds{-23475765}));
#    endif
}

ADD_TEST_CASE_2("", "string format") {  // duration
    using namespace std::chrono;

#    if !defined(__GLIBCXX__) && !defined(_LIBCPP_VERSION)
    VERIFY(uxs::format("{}", duration<int, std::atto>{1}) == "1as");
#    endif
    VERIFY(uxs::format("{}", duration<int, std::femto>{1}) == "1fs");
    VERIFY(uxs::format("{}", duration<int, std::pico>{1}) == "1ps");
    VERIFY(uxs::format("{}", duration<int, std::nano>{1}) == "1ns");
    VERIFY(uxs::format("{}", duration<int, std::micro>{1}) == "1us");
    VERIFY(uxs::format("{}", duration<int, std::milli>{1}) == "1ms");
    VERIFY(uxs::format("{}", duration<int, std::deci>{1}) == "1ds");
    VERIFY(uxs::format("{}", duration<int>{1}) == "1s");
    VERIFY(uxs::format("{}", duration<int, std::deca>{1}) == "1das");
    VERIFY(uxs::format("{}", duration<int, std::hecto>{1}) == "1hs");
    VERIFY(uxs::format("{}", duration<int, std::kilo>{1}) == "1ks");
    VERIFY(uxs::format("{}", duration<int, std::mega>{1}) == "1Ms");
    VERIFY(uxs::format("{}", duration<int, std::giga>{1}) == "1Gs");
    VERIFY(uxs::format("{}", duration<int, std::tera>{1}) == "1Ts");
    VERIFY(uxs::format("{}", duration<int, std::peta>{1}) == "1Ps");
    VERIFY(uxs::format("{}", duration<int, std::exa>{1}) == "1Es");
    VERIFY(uxs::format("{}", duration<int, std::ratio<60>>{1}) == "1min");
    VERIFY(uxs::format("{}", duration<int, std::ratio<3600>>{1}) == "1h");
    VERIFY(uxs::format("{}", duration<int, std::ratio<86400>>{1}) == "1d");
    VERIFY(uxs::format("{}", duration<int, std::ratio<45>>{1}) == "1[45]s");
    VERIFY(uxs::format("{}", duration<int, std::ratio<15, 2>>{1}) == "1[15/2]s");
    VERIFY(uxs::format("{}", duration<int, std::ratio<9, 1>>{1}) == "1[9]s");

#    if !defined(__GLIBCXX__)
    VERIFY(std::format("{}", duration<int, std::atto>{1}) == "1as");
    VERIFY(std::format("{}", duration<int, std::femto>{1}) == "1fs");
#    endif
    VERIFY(std::format("{}", duration<int, std::pico>{1}) == "1ps");
    VERIFY(std::format("{}", duration<int, std::nano>{1}) == "1ns");
    VERIFY(std::format("{}", duration<int, std::micro>{1}) == "1us" ||
           std::format("{}", duration<int, std::micro>{1}) == "1\xC2\xB5s");
    VERIFY(std::format("{}", duration<int, std::milli>{1}) == "1ms");
    VERIFY(std::format("{}", duration<int, std::deci>{1}) == "1ds");
    VERIFY(std::format("{}", duration<int>{1}) == "1s");
    VERIFY(std::format("{}", duration<int, std::deca>{1}) == "1das");
    VERIFY(std::format("{}", duration<int, std::hecto>{1}) == "1hs");
    VERIFY(std::format("{}", duration<int, std::kilo>{1}) == "1ks");
    VERIFY(std::format("{}", duration<int, std::mega>{1}) == "1Ms");
    VERIFY(std::format("{}", duration<int, std::giga>{1}) == "1Gs");
    VERIFY(std::format("{}", duration<int, std::tera>{1}) == "1Ts");
    VERIFY(std::format("{}", duration<int, std::peta>{1}) == "1Ps");
    VERIFY(std::format("{}", duration<int, std::exa>{1}) == "1Es");
    VERIFY(std::format("{}", duration<int, std::ratio<60>>{1}) == "1min");
    VERIFY(std::format("{}", duration<int, std::ratio<3600>>{1}) == "1h");
    VERIFY(std::format("{}", duration<int, std::ratio<86400>>{1}) == "1d");
    VERIFY(std::format("{}", duration<int, std::ratio<45>>{1}) == "1[45]s");
    VERIFY(std::format("{}", duration<int, std::ratio<15, 2>>{1}) == "1[15/2]s");
    VERIFY(std::format("{}", duration<int, std::ratio<9, 1>>{1}) == "1[9]s");

    VERIFY(uxs::format("{:.6}", duration<double, std::milli>{2341.456}) == "2341.46ms");
#    if !defined(_LIBCPP_VERSION)
    VERIFY(std::format("{:.6}", duration<double, std::milli>{2341.456}) == "2341.46ms");
#    endif
}

template<typename Clock, typename Duration>
auto cast_from_system_clock(std::chrono::sys_time<Duration> t) -> decltype(Clock::from_sys(t)) {
    return Clock::from_sys(t);
}

template<typename Clock, typename Duration>
auto cast_from_system_clock(std::chrono::sys_time<Duration> t) -> decltype(Clock::from_utc(
    decltype(Clock::to_utc(std::chrono::time_point<Clock, Duration>{}))::clock::from_sys(t))) {
    return Clock::from_utc(decltype(Clock::to_utc(std::chrono::time_point<Clock, Duration>{}))::clock::from_sys(t));
}

ADD_TEST_CASE_2("", "string format") {  // date & time
    using namespace std::chrono;
    using namespace std::chrono_literals;

    {
        const time_point<system_clock> epoch;
        const time_point<system_clock> t{sys_days{year_month_day{1940y, June, 26d}} + 3h + 45min + 23s + 15ms};

        VERIFY(uxs::format("{:%F}", epoch) == std::format("{:%F}", epoch));
        VERIFY(uxs::format("{:%R}", epoch) == std::format("{:%R}", epoch));
        VERIFY(uxs::format("{:%T}", epoch) == std::format("{:%T}", epoch));
        VERIFY(uxs::format("{:%z}", epoch) == std::format("{:%z}", epoch));
        VERIFY(uxs::format("{:%Z}", epoch) == std::format("{:%Z}", epoch));
        VERIFY(uxs::format("{}", epoch) == std::format("{}", epoch));
        VERIFY(uxs::format("{:%F}", t) == std::format("{:%F}", t));
        VERIFY(uxs::format("{:%R}", t) == std::format("{:%R}", t));
        VERIFY(uxs::format("{:%T}", t) == std::format("{:%T}", t));
        VERIFY(uxs::format("{:%z}", t) == std::format("{:%z}", t));
        VERIFY(uxs::format("{:%Z}", t) == std::format("{:%Z}", t));
        VERIFY(uxs::format("{}", t) == std::format("{}", t));
    }

#    if _MSC_VER >= 1930 || __GLIBCXX__ >= 20240904
    {
        const time_point<utc_clock> epoch;
        const time_point<utc_clock> t{
            cast_from_system_clock<utc_clock>(sys_days{year_month_day{1940y, June, 26d}} + 3h + 45min + 23s + 15ms)};
        VERIFY(uxs::format("{:%F}", epoch) == std::format("{:%F}", epoch));
        VERIFY(uxs::format("{:%R}", epoch) == std::format("{:%R}", epoch));
        VERIFY(uxs::format("{:%T}", epoch) == std::format("{:%T}", epoch));
        VERIFY(uxs::format("{:%z}", epoch) == std::format("{:%z}", epoch));
        VERIFY(uxs::format("{:%Z}", epoch) == std::format("{:%Z}", epoch));
        VERIFY(uxs::format("{}", epoch) == std::format("{}", epoch));
        VERIFY(uxs::format("{:%F}", t) == std::format("{:%F}", t));
        VERIFY(uxs::format("{:%R}", t) == std::format("{:%R}", t));
        VERIFY(uxs::format("{:%T}", t) == std::format("{:%T}", t));
        VERIFY(uxs::format("{:%z}", t) == std::format("{:%z}", t));
        VERIFY(uxs::format("{:%Z}", t) == std::format("{:%Z}", t));
        VERIFY(uxs::format("{}", t) == std::format("{}", t));
    }

    {
        const time_point<tai_clock> epoch;
        const time_point<tai_clock> t{
            cast_from_system_clock<tai_clock>(sys_days{year_month_day{1940y, June, 26d}} + 3h + 45min + 23s + 15ms)};
        VERIFY(uxs::format("{:%F}", epoch) == std::format("{:%F}", epoch));
        VERIFY(uxs::format("{:%R}", epoch) == std::format("{:%R}", epoch));
        VERIFY(uxs::format("{:%T}", epoch) == std::format("{:%T}", epoch));
        VERIFY(uxs::format("{:%z}", epoch) == std::format("{:%z}", epoch));
        VERIFY(uxs::format("{:%Z}", epoch) == std::format("{:%Z}", epoch));
        VERIFY(uxs::format("{}", epoch) == std::format("{}", epoch));
        VERIFY(uxs::format("{:%F}", t) == std::format("{:%F}", t));
        VERIFY(uxs::format("{:%R}", t) == std::format("{:%R}", t));
        VERIFY(uxs::format("{:%T}", t) == std::format("{:%T}", t));
        VERIFY(uxs::format("{:%z}", t) == std::format("{:%z}", t));
        VERIFY(uxs::format("{:%Z}", t) == std::format("{:%Z}", t));
        VERIFY(uxs::format("{}", t) == std::format("{}", t));
    }

    {
        const time_point<gps_clock> epoch;
        const time_point<gps_clock> t{
            cast_from_system_clock<gps_clock>(sys_days{year_month_day{1940y, June, 26d}} + 3h + 45min + 23s + 15ms)};
        VERIFY(uxs::format("{:%F}", epoch) == std::format("{:%F}", epoch));
        VERIFY(uxs::format("{:%R}", epoch) == std::format("{:%R}", epoch));
        VERIFY(uxs::format("{:%T}", epoch) == std::format("{:%T}", epoch));
        VERIFY(uxs::format("{:%z}", epoch) == std::format("{:%z}", epoch));
        VERIFY(uxs::format("{:%Z}", epoch) == std::format("{:%Z}", epoch));
        VERIFY(uxs::format("{}", epoch) == std::format("{}", epoch));
        VERIFY(uxs::format("{:%F}", t) == std::format("{:%F}", t));
        VERIFY(uxs::format("{:%R}", t) == std::format("{:%R}", t));
        VERIFY(uxs::format("{:%T}", t) == std::format("{:%T}", t));
        VERIFY(uxs::format("{:%z}", t) == std::format("{:%z}", t));
        VERIFY(uxs::format("{:%Z}", t) == std::format("{:%Z}", t));
        VERIFY(uxs::format("{}", t) == std::format("{}", t));
    }
#    endif

    {
        const time_point<file_clock> epoch;
        const time_point<file_clock> t{
            cast_from_system_clock<file_clock>(sys_days{year_month_day{1940y, June, 26d}} + 3h + 45min + 23s + 15ms)};
        VERIFY(uxs::format("{:%F}", epoch) == std::format("{:%F}", epoch));
        VERIFY(uxs::format("{:%R}", epoch) == std::format("{:%R}", epoch));
        VERIFY(uxs::format("{:%T}", epoch) == std::format("{:%T}", epoch));
        VERIFY(uxs::format("{:%z}", epoch) == std::format("{:%z}", epoch));
        VERIFY(uxs::format("{:%Z}", epoch) == std::format("{:%Z}", epoch));
        VERIFY(uxs::format("{}", epoch) == std::format("{}", epoch));
        VERIFY(uxs::format("{:%F}", t) == std::format("{:%F}", t));
        VERIFY(uxs::format("{:%R}", t) == std::format("{:%R}", t));
        VERIFY(uxs::format("{:%T}", t) == std::format("{:%T}", t));
        VERIFY(uxs::format("{:%z}", t) == std::format("{:%z}", t));
        VERIFY(uxs::format("{:%Z}", t) == std::format("{:%Z}", t));
        VERIFY(uxs::format("{}", t) == std::format("{}", t));
    }

    {
        const local_time<system_clock::duration> epoch;
        const local_time<system_clock::duration> t{local_days{year_month_day{1940y, June, 26d}} + 3h + 45min + 23s +
                                                   15ms};
        VERIFY(uxs::format("{:%F}", epoch) == std::format("{:%F}", epoch));
        VERIFY(uxs::format("{:%R}", epoch) == std::format("{:%R}", epoch));
        VERIFY(uxs::format("{:%T}", epoch) == std::format("{:%T}", epoch));
        VERIFY(uxs::format("{}", epoch) == std::format("{}", epoch));
        MUST_THROW(uxs::format(uxs::runtime_format("{:%z}"), epoch));
        MUST_THROW(uxs::format(uxs::runtime_format("{:%Z}"), epoch));
        VERIFY(uxs::format("{:%F}", t) == std::format("{:%F}", t));
        VERIFY(uxs::format("{:%R}", t) == std::format("{:%R}", t));
        VERIFY(uxs::format("{:%T}", t) == std::format("{:%T}", t));
        VERIFY(uxs::format("{}", t) == std::format("{}", t));
        VERIFY(uxs::format(L"{}", t) == std::format(L"{}", t));
    }

#    if _MSC_VER >= 1930 || __GLIBCXX__ >= 20240904
    {
        const zoned_time<system_clock::duration> epoch;
        const zoned_time<system_clock::duration> t{
            current_zone(), sys_days{year_month_day{1940y, June, 26d}} + 3h + 45min + 23s + 15ms};

        VERIFY(uxs::format("{:%F}", epoch) == std::format("{:%F}", epoch));
        VERIFY(uxs::format("{:%R}", epoch) == std::format("{:%R}", epoch));
        VERIFY(uxs::format("{:%T}", epoch) == std::format("{:%T}", epoch));
        VERIFY(uxs::format("{:%z}", epoch) == std::format("{:%z}", epoch));
        VERIFY(uxs::format("{:%Z}", epoch) == std::format("{:%Z}", epoch));

#        if !defined(__GLIBCXX__)
        VERIFY(uxs::format("{}", epoch) == std::format("{}", epoch));
        VERIFY(uxs::format(L"{}", epoch) == std::format(L"{}", epoch));
#        endif

        VERIFY(uxs::format("{:%F}", t) == std::format("{:%F}", t));
        VERIFY(uxs::format("{:%R}", t) == std::format("{:%R}", t));
        VERIFY(uxs::format("{:%T}", t) == std::format("{:%T}", t));
        VERIFY(uxs::format("{:%z}", t) == std::format("{:%z}", t));
        VERIFY(uxs::format("{:%Z}", t) == std::format("{:%Z}", t));

#        if !defined(__GLIBCXX__)
        VERIFY(uxs::format("{}", t.get_info()) == std::format("{}", t.get_info()));
        VERIFY(uxs::format("L{}", t.get_info()) == std::format("L{}", t.get_info()));
#        endif

#        if !defined(__GLIBCXX__)
        VERIFY(uxs::format("{:%z}", t.get_info()) == std::format("{:%z}", t.get_info()));
        VERIFY(uxs::format("{:%Z}", t.get_info()) == std::format("{:%Z}", t.get_info()));
#        endif

#        if !defined(__GLIBCXX__)
        VERIFY(uxs::format("{}", t) == std::format("{}", t));
        VERIFY(uxs::format(L"{}", t) == std::format(L"{}", t));
#        endif

#        if !defined(__GLIBCXX__)
        std::chrono::local_info li0{0, t.get_info()};
        std::chrono::local_info li1{1, t.get_info()};
        std::chrono::local_info li2{2, t.get_info()};
        std::chrono::local_info li3{100, t.get_info()};
        std::chrono::local_info li4{-100, t.get_info()};

        VERIFY(uxs::format("{}", li0) == std::format("{}", li0));
        VERIFY(uxs::format("{}", li1) == std::format("{}", li1));
        VERIFY(uxs::format("{}", li2) == std::format("{}", li2));
        VERIFY(uxs::format("{}", li3) == std::format("{}", li3));
        VERIFY(uxs::format("{}", li4) == std::format("{}", li4));
        VERIFY(uxs::format("{:%Z}", li0) == std::format("{:%Z}", li0));
#        endif

        const zoned_time<system_clock::duration> now{current_zone(), system_clock::now()};
        VERIFY(uxs::format("{:%c %Z}.", now) == std::format("{:%c %Z}.", now));
#        if !defined(__GLIBCXX__)
        VERIFY(uxs::format("{}.", now) == std::format("{}.", now));
#        endif
    }
#    endif
}
#endif

//-----------------------------------------------------------------------------
// Performance tests

constexpr int PERFORMANCE_N_SECS = 5;

template<typename Func>
double performance_format_to_string(const Func& fn, int n_secs) {
    static const int loop_count = 10000;

    std::size_t max_len = 0;
    std::array<char, 128> buf;
    const auto test_func = [&fn, &buf, &max_len]() {
        for (int i = 0; i < loop_count; ++i) {
            const std::size_t len = fn(buf.data(), buf.data() + buf.size(), i);
            max_len = std::max(max_len, len);
        }
    };

    return uxs_testsuite::measure_performance(n_secs, test_func) / loop_count;
}

ADD_TEST_CASE_2("2-performance", "format string") {
    const double result = performance_format_to_string(
        [](char* first, char* /*last*/, int i) {
            return static_cast<std::size_t>(
                uxs::format_to(first, "{:.10f}:{:04}:{:+}:{}:{}:{}:%\n", 1.234 * i, i, 3.13 * i, "str",
                               reinterpret_cast<void*>(static_cast<uintptr_t>(i)), static_cast<char>('A' + i % 26)) -
                first);
        },
        PERFORMANCE_N_SECS);
    uxs_testsuite::TestSystem::instance().set_result(result);
}

ADD_TEST_CASE_2("2-performance", "format string") {
    const double result = performance_format_to_string(
        [](char* first, char* /*last*/, int i) {
            return std::sprintf(first, "%0.10f:%04d:%+g:%s:%p:%c:%%\n", 1.234 * i, i, 3.13 * i, "str",
                                reinterpret_cast<void*>(static_cast<uintptr_t>(i)), static_cast<char>('A' + i % 26));
        },
        PERFORMANCE_N_SECS);
    uxs_testsuite::TestSystem::instance().set_result(result, "libc");
}

ADD_TEST_CASE_2("2-performance", "format string") {
    const double result = performance_format_to_string(
        [](char* /*first*/, char* /*last*/, int i) {
            std::ostringstream ss;
            ss << std::setprecision(10) << std::fixed << 1.234 * i << ':' << std::resetiosflags(std::ios::floatfield)
               << std::setw(4) << std::setfill('0') << i << std::setfill(' ') << ':'
               << std::setiosflags(std::ios::showpos) << 3.13 * i << std::resetiosflags(std::ios::showpos) << ':'
               << "str" << ':' << reinterpret_cast<void*>(static_cast<uintptr_t>(i)) << ':'
               << static_cast<char>('A' + i % 26) << ":%\n"
               << std::flush;
            std::string s = std::move(ss).str();
            return s.size();
        },
        PERFORMANCE_N_SECS);
    uxs_testsuite::TestSystem::instance().set_result(result, "std::ostringstream");
}

ADD_TEST_CASE_2("2-performance", "format string") {
    const double result = performance_format_to_string(
        [](char* first, char* /*last*/, int i) {
            return static_cast<std::size_t>(
                fmt::format_to(first, "{:.10f}:{:04}:{:+}:{}:{}:{}:%\n", 1.234 * i, i, 3.13 * i, "str",
                               reinterpret_cast<void*>(static_cast<uintptr_t>(i)), static_cast<char>('A' + i % 26)) -
                first);
        },
        PERFORMANCE_N_SECS);
    uxs_testsuite::TestSystem::instance().set_result(result, "{fmt}");
}

#if HAS_CPP_LIB_FORMAT != 0
ADD_TEST_CASE_2("2-performance", "format string") {
    const double result = performance_format_to_string(
        [](char* first, char* /*last*/, int i) {
            return static_cast<std::size_t>(
                std::format_to(first, "{:.10f}:{:04}:{:+}:{}:{}:{}:%\n", 1.234 * i, i, 3.13 * i, "str",
                               reinterpret_cast<void*>(static_cast<uintptr_t>(i)), static_cast<char>('A' + i % 26)) -
                first);
        },
        PERFORMANCE_N_SECS);
    uxs_testsuite::TestSystem::instance().set_result(result, "std::format_to");
}
#endif

}  // namespace

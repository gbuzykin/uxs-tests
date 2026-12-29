#pragma once

#include "uxs_testsuite/suite.h"  // IWYU pragma: keep

#include <uxs/iterator.h>

#include <iterator>

#define MUST_THROW(...) \
    do { \
        try { \
            __VA_ARGS__; \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, #__VA_ARGS__)); \
        } catch (const uxs::db::bad_value_access& e) { (void)e; } \
    } while (false)

#define CHECK_ARRAY(...) \
    do { \
        if (!uxs_testsuite::check_array(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "db::value mismatched")); \
        } \
    } while (false)

#define CHECK_OBJECT(...) \
    do { \
        if (!uxs_testsuite::check_object(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "db::value mismatched")); \
        } \
    } while (false)

#define CHECK_ARRAY_EMPTY(...) \
    do { \
        if (!uxs_testsuite::check_array_empty(__VA_ARGS__)) { \
            throw std::runtime_error( \
                uxs_testsuite::report_error(__FILE__, __LINE__, "db::value is not an empty array")); \
        } \
    } while (false)

#define CHECK_OBJECT_EMPTY(...) \
    do { \
        if (!uxs_testsuite::check_object_empty(__VA_ARGS__)) { \
            throw std::runtime_error( \
                uxs_testsuite::report_error(__FILE__, __LINE__, "db::value is not an empty object")); \
        } \
    } while (false)

namespace uxs_testsuite {

template<typename Range>
bool check_array(const uxs::db::value& v, const Range& r) {
    if (v.type() != uxs::db::dtype::array) { return false; }
    if (v.size() != r.size()) { return false; }
    const auto arr = v.as_array();
    if (std::distance(arr.begin(), arr.end()) != static_cast<std::ptrdiff_t>(r.size())) { return false; }
    if (r.size() == 0 && (!arr.empty() || arr.begin() != arr.end())) { return false; }
    if (r.size() != 0 && arr.empty()) { return false; }
    if (!std::equal(arr.begin(), arr.end(), r.begin())) { return false; }
    if (!std::equal(arr.rbegin(), arr.rend(), std::make_reverse_iterator(r.end()))) { return false; }
    return true;
}

inline bool check_array_empty(const uxs::db::value& v) {
    if (v.type() != uxs::db::dtype::array) { return false; }
    if (v.size() != 0) { return false; }
    const auto arr = v.as_array();
    if (std::distance(arr.begin(), arr.end()) != 0) { return false; }
    if (!arr.empty() || arr.begin() != arr.end()) { return false; }
    return true;
}

template<typename Range, typename = std::enable_if_t<std::is_same<est::range_element_t<Range>, uxs::db::value>::value>>
bool check_object(const uxs::db::value& v, const Range& r) {
    if (v.type() != uxs::db::dtype::object) { return false; }
    if (v.size() != r.size()) { return false; }
    const auto obj = v.as_object();
    if (std::distance(obj.begin(), obj.end()) != static_cast<std::ptrdiff_t>(r.size())) { return false; }
    if (r.size() == 0 && (!obj.empty() || obj.begin() != obj.end())) { return false; }
    if (r.size() != 0 && obj.empty()) { return false; }
    const auto comp = [](decltype(*obj.begin()) lhs, decltype(*r.begin()) rhs) {
        return lhs.key() == rhs.at(0).as_string_view() && lhs.value() == rhs.at(1);
    };
    if (!std::equal(obj.begin(), obj.end(), r.begin(), comp)) { return false; }
    if (!std::equal(obj.rbegin(), obj.rend(), std::make_reverse_iterator(r.end()), comp)) { return false; }
    return true;
}

template<typename Range, typename... Dummy>
bool check_object(const uxs::db::value& v, const Range& r, Dummy&&...) {
    static_assert(sizeof...(Dummy) == 0, "invalid function argument count");
    if (v.type() != uxs::db::dtype::object) { return false; }
    if (v.size() != r.size()) { return false; }
    const auto obj = v.as_object();
    if (std::distance(obj.begin(), obj.end()) != static_cast<std::ptrdiff_t>(r.size())) { return false; }
    if (r.size() == 0 && (!obj.empty() || obj.begin() != obj.end())) { return false; }
    if (r.size() != 0 && obj.empty()) { return false; }
    const auto comp = [](decltype(*obj.begin()) lhs, decltype(*r.begin()) rhs) {
        return lhs.key() == std::get<0>(rhs) && lhs.value() == std::get<1>(rhs);
    };
    if (!std::equal(obj.begin(), obj.end(), r.begin(), comp)) { return false; }
    if (!std::equal(obj.rbegin(), obj.rend(), std::make_reverse_iterator(r.end()), comp)) { return false; }
    return true;
}

inline bool check_object_empty(const uxs::db::value& v) {
    if (v.type() != uxs::db::dtype::object) { return false; }
    if (v.size() != 0) { return false; }
    const auto obj = v.as_object();
    if (std::distance(obj.begin(), obj.end()) != 0) { return false; }
    if (!obj.empty() || obj.begin() != obj.end()) { return false; }
    return true;
}

}  // namespace uxs_testsuite

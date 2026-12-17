#pragma once

#include "suite.h"  // IWYU pragma: keep

#include <uxs/db/value.h>

#include <iterator>

#define MUST_THROW(x) \
    try { \
        x; \
        VERIFY(false); \
    } catch (const uxs::db::bad_value_access&) {}

#define CHECK_ARRAY(...) \
    if (!uxs_testsuite::array_check(__VA_ARGS__)) { \
        throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "db::value mismatched")); \
    }

#define CHECK_OBJECT(...) \
    if (!uxs_testsuite::object_check(__VA_ARGS__)) { \
        throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "db::value mismatched")); \
    }

#define CHECK_ARRAY_EMPTY(x) \
    { \
        const auto& __v = x; \
        auto __r = __v.as_array(); \
        if (__v.type() != uxs::db::dtype::array || !__v.empty() || __v.size() != 0 || __r.begin() != __r.end()) { \
            throw std::runtime_error( \
                uxs_testsuite::report_error(__FILE__, __LINE__, "db::value is not an empty array")); \
        } \
    }

#define CHECK_RECORD_EMPTY(x) \
    { \
        const auto& __v = x; \
        auto __r = __v.as_object(); \
        if (!__v.empty() || __v.size() != 0 || __r.begin() != __r.end()) { \
            throw std::runtime_error( \
                uxs_testsuite::report_error(__FILE__, __LINE__, "db::value is not an empty object")); \
        } \
    }

namespace uxs_testsuite {

template<typename InputIt>
bool array_check(const uxs::db::value& v, size_t sz, InputIt src) {
    if (v.type() != uxs::db::dtype::array || v.size() != sz) { return false; }
    auto r = v.as_array();
    if (std::distance(r.begin(), r.end()) != static_cast<ptrdiff_t>(sz)) { return false; }
    for (auto it = r.begin(); it != r.end(); (void)++it, ++src) {
        if (!(*it == *src)) { return false; }
    }
    for (auto it = r.rbegin(); it != r.rend(); ++it) {
        --src;
        if (!(*it == *src)) { return false; }
    }
    return true;
}

template<typename InputIt,
         typename = std::enable_if_t<std::is_same<est::iterator_value_t<InputIt>, uxs::db::value>::value>>
bool object_check(const uxs::db::value& v, size_t sz, InputIt src) {
    if (v.type() != uxs::db::dtype::object || v.size() != sz) { return false; }
    auto r = v.as_object();
    if (std::distance(r.begin(), r.end()) != static_cast<ptrdiff_t>(sz)) { return false; }
    for (auto it = r.begin(); it != r.end(); ++src, ++it) {
        if (!((*it).key() == src->at(0).as_string_view() && (*it).value() == src->at(1))) { return false; }
    }
    for (auto it = r.rbegin(); it != r.rend(); ++it) {
        --src;
        if (!((*it).key() == src->at(0).as_string_view() && (*it).value() == src->at(1))) { return false; }
    }
    return true;
}

template<typename InputIt, typename... Dummy>
bool object_check(const uxs::db::value& v, size_t sz, InputIt src, Dummy&&...) {
    static_assert(sizeof...(Dummy) == 0, "invalid function argument count");
    if (v.type() != uxs::db::dtype::object || v.size() != sz) { return false; }
    auto r = v.as_object();
    if (std::distance(r.begin(), r.end()) != static_cast<ptrdiff_t>(sz)) { return false; }
    for (auto it = r.begin(); it != r.end(); ++src, ++it) {
        if (!(it->key() == std::get<0>(*src) && it->value() == std::get<1>(*src))) { return false; }
    }
    for (auto it = r.rbegin(); it != r.rend(); ++it) {
        --src;
        if (!(it->key() == std::get<0>(*src) && it->value() == std::get<1>(*src))) { return false; }
    }
    return true;
}

}  // namespace uxs_testsuite

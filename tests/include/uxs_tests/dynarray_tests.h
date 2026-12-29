#pragma once

#include "uxs_testsuite/suite.h"  // IWYU pragma: keep

#include <uxs/dynarray.h>

#define CHECK(...) \
    do { \
        if (!check_dynarray(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "dynarray mismatched")); \
        } \
    } while (false)

#define CHECK_WITH_TAG(tag, ...) \
    do { \
        if (!check_dynarray(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "dynarray mismatched", tag)); \
        } \
    } while (false)

#define CHECK_EMPTY(...) \
    do { \
        if (!check_dynarray_empty(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "dynarray is not empty")); \
        } \
    } while (false)

namespace uxs_testsuite {

template<typename Ty, typename Alloc, typename Range>
bool check_dynarray(const uxs::detail::dynarray_base<Ty, Alloc>& v, const Range& r) {
    if (v.size() != r.size()) { return false; }
    if (std::distance(v.begin(), v.end()) != static_cast<std::ptrdiff_t>(r.size())) { return false; }
    if (r.size() == 0 && (!v.empty() || v.begin() != v.end())) { return false; }
    if (r.size() != 0 && v.empty()) { return false; }
    if (!std::equal(v.begin(), v.end(), r.begin())) { return false; }
    if (!std::equal(v.rbegin(), v.rend(), std::make_reverse_iterator(r.end()))) { return false; }
    return true;
}

template<typename Ty, typename Alloc>
bool check_dynarray_empty(const uxs::detail::dynarray_base<Ty, Alloc>& v) {
    if (v.size() != 0) { return false; }
    if (std::distance(v.begin(), v.end()) != 0) { return false; }
    if (!v.empty() || v.begin() != v.end()) { return false; }
    return true;
}

}  // namespace uxs_testsuite

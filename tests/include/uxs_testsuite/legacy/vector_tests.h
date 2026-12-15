#pragma once

#include "uxs_testsuite/suite.h"  // IWYU pragma: keep

#include <uxs-legacy/vector.h>

#define CHECK(...) \
    if (!uxs_testsuite::vector_check(__VA_ARGS__)) { \
        throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "vector mismatched")); \
    }

#define CHECK_EMPTY(x) \
    { \
        const auto& __v = x; \
        if (__v.size() != 0 || __v.begin() != __v.end()) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "vector is not empty")); \
        } \
    }

namespace uxs_testsuite {

template<typename Ty, typename Alloc, typename InputIt>
bool vector_check(const uxs::vector<Ty, Alloc>& v, size_t sz, InputIt src) {
    if (v.size() != sz) { return false; }
    if (v.begin() != v.cbegin()) { return false; }
    if (v.end() != v.cend()) { return false; }
    if (std::distance(v.begin(), v.end()) != static_cast<ptrdiff_t>(sz)) { return false; }
    for (auto it = v.begin(); it != v.end(); (void)++it, ++src) {
        if (!(*it == *src)) { return false; }
    }
    for (auto it = v.rbegin(); it != v.rend(); ++it) {
        --src;
        if (!(*it == *src)) { return false; }
    }
    return true;
}

}  // namespace uxs_testsuite

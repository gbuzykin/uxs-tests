#pragma once

#include "uxs_testsuite/suite.h"  // IWYU pragma: keep

#include <uxs-legacy/list.h>

#define CHECK(...) \
    if (!uxs_testsuite::list_check(__VA_ARGS__)) { \
        throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "list mismatched")); \
    }

#define CHECK_EMPTY(x) \
    { \
        const auto& __l = x; \
        if (__l.size() != 0 || __l.begin() != __l.end()) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "list is not empty")); \
        } \
    }

namespace uxs_testsuite {

template<typename Ty, typename Alloc, typename InputIt>
bool list_check(const uxs::list<Ty, Alloc>& l, size_t sz, InputIt src) {
    if (l.size() != sz) { return false; }
    if (l.begin() != l.cbegin()) { return false; }
    if (l.end() != l.cend()) { return false; }
    if (std::distance(l.begin(), l.end()) != static_cast<ptrdiff_t>(sz)) { return false; }
    for (auto it = l.begin(); it != l.end(); (void)++it, ++src) {
        if (!(*it == *src)) { return false; }
    }
    for (auto it = l.rbegin(); it != l.rend(); ++it) {
        --src;
        if (!(*it == *src)) { return false; }
    }
    return true;
}

}  // namespace uxs_testsuite

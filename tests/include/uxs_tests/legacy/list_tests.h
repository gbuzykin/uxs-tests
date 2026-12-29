#pragma once

#include "uxs_testsuite/suite.h"  // IWYU pragma: keep

#include <uxs-legacy/list.h>

#define CHECK(...) \
    do { \
        if (!uxs_testsuite::check_list(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "list mismatched")); \
        } \
    } while (false)

#define CHECK_WITH_TAG(tag, ...) \
    do { \
        if (!uxs_testsuite::check_list(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "list mismatched", tag)); \
        } \
    } while (false)

#define CHECK_EMPTY(...) \
    do { \
        if (!uxs_testsuite::check_list_empty(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "list is not empty")); \
        } \
    } while (false)

namespace uxs_testsuite {

template<typename Ty, typename Alloc, typename Range>
bool check_list(const uxs::list<Ty, Alloc>& l, const Range& r) {
    if (l.size() != r.size()) { return false; }
    if (std::distance(l.begin(), l.end()) != static_cast<std::ptrdiff_t>(r.size())) { return false; }
    if (r.size() == 0 && (!l.empty() || l.begin() != l.end())) { return false; }
    if (r.size() != 0 && l.empty()) { return false; }
    if (!std::equal(l.begin(), l.end(), r.begin())) { return false; }
    if (!std::equal(l.rbegin(), l.rend(), std::make_reverse_iterator(r.end()))) { return false; }
    return true;
}

template<typename Ty, typename Alloc>
bool check_list_empty(const uxs::list<Ty, Alloc>& l) {
    if (l.size() != 0) { return false; }
    if (std::distance(l.begin(), l.end()) != 0) { return false; }
    if (!l.empty() || l.begin() != l.end()) { return false; }
    return true;
}

}  // namespace uxs_testsuite

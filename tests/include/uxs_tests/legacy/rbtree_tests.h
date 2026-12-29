#pragma once

#include "uxs_testsuite/suite.h"  // IWYU pragma: keep

#include <uxs-legacy/rbtree.h>
#include <uxs-legacy/rbtree_base.h>

#define CHECK(...) \
    do { \
        if (!uxs_testsuite::check_rbtree(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "tree mismatched")); \
        } \
    } while (false)

#define CHECK_EMPTY(...) \
    do { \
        if (!uxs_testsuite::check_rbtree_empty(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, "tree is not empty")); \
        } \
    } while (false)

namespace uxs_testsuite {

bool check_rbtree_balance(uxs::rbtree_node_t* node, int& black, int cur_black = 0,
                          uxs::rbtree_node_t::color_t color = uxs::rbtree_node_t::color_t::red);

template<typename NodeTy, typename Alloc, typename Comp, typename Range>
bool check_rbtree(const uxs::detail::rbtree_base<NodeTy, Alloc, Comp>& t, const Range& r) {
    if (t.size() != r.size()) { return false; }
    if (std::distance(t.begin(), t.end()) != static_cast<std::ptrdiff_t>(r.size())) { return false; }
    if (r.size() == 0 && (!t.empty() || t.begin() != t.end())) { return false; }
    int black = 0;
    if (r.size() != 0 && (t.empty() || !check_rbtree_balance(t.end().node()->left, black))) { return false; }
    if (!std::equal(t.begin(), t.end(), r.begin())) { return false; }
    if (!std::equal(t.rbegin(), t.rend(), std::make_reverse_iterator(r.end()))) { return false; }
    return true;
}

template<typename NodeTy, typename Alloc, typename Comp>
bool check_rbtree_empty(const uxs::detail::rbtree_base<NodeTy, Alloc, Comp>& t) {
    if (t.size() != 0) { return false; }
    if (std::distance(t.begin(), t.end()) != 0) { return false; }
    if (!t.empty() || t.begin() != t.end()) { return false; }
    return true;
}

}  // namespace uxs_testsuite

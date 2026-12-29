#include "uxs_testsuite/suite.h"

#include <uxs-legacy/pool_allocator.h>
#include <uxs-legacy/rbtree_base.h>
#include <uxs-legacy/set.h>

#include <functional>
#include <set>

namespace {

using uxs_testsuite::TestType;

template<typename Ty>
using Pool = uxs::pool_allocator<Ty>;

template<typename Ty>
using GlobalPool = uxs::global_pool_allocator<Ty>;

#define ADD_SET_TEST_CASE(...) \
    ADD_TEST_CASE_2("3-metrics <legacy>", "sizeof(" #__VA_ARGS__ ")") { \
        uxs_testsuite::TestSystem::instance().set_result(static_cast<int>(sizeof(uxs::__VA_ARGS__))); \
    } \
    static_assert(true, "")

#define ADD_SET_TEST_CASE_STL(...) \
    ADD_TEST_CASE_2("3-metrics <legacy>", "sizeof(" #__VA_ARGS__ ")") { \
        uxs_testsuite::TestSystem::instance().set_result(static_cast<int>(sizeof(std::__VA_ARGS__)), "STL"); \
    } \
    static_assert(true, "")

ADD_SET_TEST_CASE(set<TestType>);
ADD_SET_TEST_CASE(set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE(set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE(set<TestType>::iterator);
ADD_SET_TEST_CASE(detail::set_node_type<TestType>);

ADD_SET_TEST_CASE_STL(set<TestType>);
ADD_SET_TEST_CASE_STL(set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE_STL(set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE_STL(set<TestType>::iterator);

}  // namespace

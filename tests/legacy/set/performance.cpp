#include "uxs_tests/legacy/rbtree_performance.h"

#include <uxs-legacy/pool_allocator.h>
#include <uxs-legacy/set.h>

#include <functional>
#include <set>

namespace {

constexpr int PERFORMANCE_N_SECS = 5;

using uxs_testsuite::TestType;

template<typename Ty>
using Pool = uxs::pool_allocator<Ty>;

template<typename Ty>
using GlobalPool = uxs::global_pool_allocator<Ty>;

#define ADD_SET_TEST_CASE(test, ...) \
    ADD_TEST_CASE_2("2-performance <legacy>", #__VA_ARGS__ ": " #test) { \
        const double result = uxs_testsuite::performance_##test<uxs::__VA_ARGS__>(PERFORMANCE_N_SECS); \
        uxs_testsuite::TestSystem::instance().set_result(result); \
    } \
    static_assert(true, "")

#define ADD_SET_TEST_CASE_STL(test, ...) \
    ADD_TEST_CASE_2("2-performance <legacy>", #__VA_ARGS__ ": " #test) { \
        const double result = uxs_testsuite::performance_##test<std::__VA_ARGS__>(PERFORMANCE_N_SECS); \
        uxs_testsuite::TestSystem::instance().set_result(result, "STL"); \
    } \
    static_assert(true, "")

ADD_SET_TEST_CASE(insert, set<TestType>);
ADD_SET_TEST_CASE(insert, set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE(insert, set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE(insert, set<int>);
ADD_SET_TEST_CASE(insert, set<int, std::less<int>, Pool<int>>);
ADD_SET_TEST_CASE(insert, set<int, std::less<int>, GlobalPool<int>>);

ADD_SET_TEST_CASE_STL(insert, set<TestType>);
ADD_SET_TEST_CASE_STL(insert, set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE_STL(insert, set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE_STL(insert, set<int>);
ADD_SET_TEST_CASE_STL(insert, set<int, std::less<int>, Pool<int>>);
ADD_SET_TEST_CASE_STL(insert, set<int, std::less<int>, GlobalPool<int>>);

ADD_SET_TEST_CASE(forward, set<TestType>);
ADD_SET_TEST_CASE(forward, set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE(forward, set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE(forward, set<int>);
ADD_SET_TEST_CASE(forward, set<int, std::less<int>, Pool<int>>);
ADD_SET_TEST_CASE(forward, set<int, std::less<int>, GlobalPool<int>>);

ADD_SET_TEST_CASE_STL(forward, set<TestType>);
ADD_SET_TEST_CASE_STL(forward, set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE_STL(forward, set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE_STL(forward, set<int>);
ADD_SET_TEST_CASE_STL(forward, set<int, std::less<int>, Pool<int>>);
ADD_SET_TEST_CASE_STL(forward, set<int, std::less<int>, GlobalPool<int>>);

ADD_SET_TEST_CASE(backward, set<TestType>);
ADD_SET_TEST_CASE(backward, set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE(backward, set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE(backward, set<int>);
ADD_SET_TEST_CASE(backward, set<int, std::less<int>, Pool<int>>);
ADD_SET_TEST_CASE(backward, set<int, std::less<int>, GlobalPool<int>>);

ADD_SET_TEST_CASE_STL(backward, set<TestType>);
ADD_SET_TEST_CASE_STL(backward, set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE_STL(backward, set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE_STL(backward, set<int>);
ADD_SET_TEST_CASE_STL(backward, set<int, std::less<int>, Pool<int>>);
ADD_SET_TEST_CASE_STL(backward, set<int, std::less<int>, GlobalPool<int>>);

ADD_SET_TEST_CASE(find, set<TestType>);
ADD_SET_TEST_CASE(find, set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE(find, set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE(find, set<int>);
ADD_SET_TEST_CASE(find, set<int, std::less<int>, Pool<int>>);
ADD_SET_TEST_CASE(find, set<int, std::less<int>, GlobalPool<int>>);

ADD_SET_TEST_CASE_STL(find, set<TestType>);
ADD_SET_TEST_CASE_STL(find, set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE_STL(find, set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE_STL(find, set<int>);
ADD_SET_TEST_CASE_STL(find, set<int, std::less<int>, Pool<int>>);
ADD_SET_TEST_CASE_STL(find, set<int, std::less<int>, GlobalPool<int>>);

ADD_SET_TEST_CASE(mixed, set<TestType>);
ADD_SET_TEST_CASE(mixed, set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE(mixed, set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE(mixed, set<int>);
ADD_SET_TEST_CASE(mixed, set<int, std::less<int>, Pool<int>>);
ADD_SET_TEST_CASE(mixed, set<int, std::less<int>, GlobalPool<int>>);

ADD_SET_TEST_CASE_STL(mixed, set<TestType>);
ADD_SET_TEST_CASE_STL(mixed, set<TestType, std::less<TestType>, Pool<TestType>>);
ADD_SET_TEST_CASE_STL(mixed, set<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_SET_TEST_CASE_STL(mixed, set<int>);
ADD_SET_TEST_CASE_STL(mixed, set<int, std::less<int>, Pool<int>>);
ADD_SET_TEST_CASE_STL(mixed, set<int, std::less<int>, GlobalPool<int>>);

}  // namespace

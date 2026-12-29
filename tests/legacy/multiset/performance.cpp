#include "uxs_tests/legacy/rbtree_performance.h"

#include <uxs-legacy/multiset.h>
#include <uxs-legacy/pool_allocator.h>

#include <functional>
#include <set>

namespace {

constexpr int PERFORMANCE_N_SECS = 5;

using uxs_testsuite::TestType;

template<typename Ty>
using Pool = uxs::pool_allocator<Ty>;

template<typename Ty>
using GlobalPool = uxs::global_pool_allocator<Ty>;

#define ADD_MULTISET_TEST_CASE(test, ...) \
    ADD_TEST_CASE_2("2-performance <legacy>", #__VA_ARGS__ ": " #test) { \
        const double result = uxs_testsuite::performance_##test<uxs::__VA_ARGS__>(PERFORMANCE_N_SECS); \
        uxs_testsuite::TestSystem::instance().set_result(result); \
    } \
    static_assert(true, "")

#define ADD_MULTISET_TEST_CASE_STL(test, ...) \
    ADD_TEST_CASE_2("2-performance <legacy>", #__VA_ARGS__ ": " #test) { \
        const double result = uxs_testsuite::performance_##test<std::__VA_ARGS__>(PERFORMANCE_N_SECS); \
        uxs_testsuite::TestSystem::instance().set_result(result, "STL"); \
    } \
    static_assert(true, "")

ADD_MULTISET_TEST_CASE(insert, multiset<TestType>);
ADD_MULTISET_TEST_CASE(insert, multiset<TestType, std::less<TestType>, Pool<TestType>>);
ADD_MULTISET_TEST_CASE(insert, multiset<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_MULTISET_TEST_CASE(insert, multiset<int>);
ADD_MULTISET_TEST_CASE(insert, multiset<int, std::less<int>, Pool<int>>);
ADD_MULTISET_TEST_CASE(insert, multiset<int, std::less<int>, GlobalPool<int>>);

ADD_MULTISET_TEST_CASE_STL(insert, multiset<TestType>);
ADD_MULTISET_TEST_CASE_STL(insert, multiset<TestType, std::less<TestType>, Pool<TestType>>);
ADD_MULTISET_TEST_CASE_STL(insert, multiset<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_MULTISET_TEST_CASE_STL(insert, multiset<int>);
ADD_MULTISET_TEST_CASE_STL(insert, multiset<int, std::less<int>, Pool<int>>);
ADD_MULTISET_TEST_CASE_STL(insert, multiset<int, std::less<int>, GlobalPool<int>>);

ADD_MULTISET_TEST_CASE(forward, multiset<TestType>);
ADD_MULTISET_TEST_CASE(forward, multiset<TestType, std::less<TestType>, Pool<TestType>>);
ADD_MULTISET_TEST_CASE(forward, multiset<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_MULTISET_TEST_CASE(forward, multiset<int>);
ADD_MULTISET_TEST_CASE(forward, multiset<int, std::less<int>, Pool<int>>);
ADD_MULTISET_TEST_CASE(forward, multiset<int, std::less<int>, GlobalPool<int>>);

ADD_MULTISET_TEST_CASE_STL(forward, multiset<TestType>);
ADD_MULTISET_TEST_CASE_STL(forward, multiset<TestType, std::less<TestType>, Pool<TestType>>);
ADD_MULTISET_TEST_CASE_STL(forward, multiset<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_MULTISET_TEST_CASE_STL(forward, multiset<int>);
ADD_MULTISET_TEST_CASE_STL(forward, multiset<int, std::less<int>, Pool<int>>);
ADD_MULTISET_TEST_CASE_STL(forward, multiset<int, std::less<int>, GlobalPool<int>>);

ADD_MULTISET_TEST_CASE(backward, multiset<TestType>);
ADD_MULTISET_TEST_CASE(backward, multiset<TestType, std::less<TestType>, Pool<TestType>>);
ADD_MULTISET_TEST_CASE(backward, multiset<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_MULTISET_TEST_CASE(backward, multiset<int>);
ADD_MULTISET_TEST_CASE(backward, multiset<int, std::less<int>, Pool<int>>);
ADD_MULTISET_TEST_CASE(backward, multiset<int, std::less<int>, GlobalPool<int>>);

ADD_MULTISET_TEST_CASE_STL(backward, multiset<TestType>);
ADD_MULTISET_TEST_CASE_STL(backward, multiset<TestType, std::less<TestType>, Pool<TestType>>);
ADD_MULTISET_TEST_CASE_STL(backward, multiset<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_MULTISET_TEST_CASE_STL(backward, multiset<int>);
ADD_MULTISET_TEST_CASE_STL(backward, multiset<int, std::less<int>, Pool<int>>);
ADD_MULTISET_TEST_CASE_STL(backward, multiset<int, std::less<int>, GlobalPool<int>>);

ADD_MULTISET_TEST_CASE(find, multiset<TestType>);
ADD_MULTISET_TEST_CASE(find, multiset<TestType, std::less<TestType>, Pool<TestType>>);
ADD_MULTISET_TEST_CASE(find, multiset<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_MULTISET_TEST_CASE(find, multiset<int>);
ADD_MULTISET_TEST_CASE(find, multiset<int, std::less<int>, Pool<int>>);
ADD_MULTISET_TEST_CASE(find, multiset<int, std::less<int>, GlobalPool<int>>);

ADD_MULTISET_TEST_CASE_STL(find, multiset<TestType>);
ADD_MULTISET_TEST_CASE_STL(find, multiset<TestType, std::less<TestType>, Pool<TestType>>);
ADD_MULTISET_TEST_CASE_STL(find, multiset<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_MULTISET_TEST_CASE_STL(find, multiset<int>);
ADD_MULTISET_TEST_CASE_STL(find, multiset<int, std::less<int>, Pool<int>>);
ADD_MULTISET_TEST_CASE_STL(find, multiset<int, std::less<int>, GlobalPool<int>>);

ADD_MULTISET_TEST_CASE(mixed, multiset<TestType>);
ADD_MULTISET_TEST_CASE(mixed, multiset<TestType, std::less<TestType>, Pool<TestType>>);
ADD_MULTISET_TEST_CASE(mixed, multiset<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_MULTISET_TEST_CASE(mixed, multiset<int>);
ADD_MULTISET_TEST_CASE(mixed, multiset<int, std::less<int>, Pool<int>>);
ADD_MULTISET_TEST_CASE(mixed, multiset<int, std::less<int>, GlobalPool<int>>);

ADD_MULTISET_TEST_CASE_STL(mixed, multiset<TestType>);
ADD_MULTISET_TEST_CASE_STL(mixed, multiset<TestType, std::less<TestType>, Pool<TestType>>);
ADD_MULTISET_TEST_CASE_STL(mixed, multiset<TestType, std::less<TestType>, GlobalPool<TestType>>);
ADD_MULTISET_TEST_CASE_STL(mixed, multiset<int>);
ADD_MULTISET_TEST_CASE_STL(mixed, multiset<int, std::less<int>, Pool<int>>);
ADD_MULTISET_TEST_CASE_STL(mixed, multiset<int, std::less<int>, GlobalPool<int>>);

}  // namespace

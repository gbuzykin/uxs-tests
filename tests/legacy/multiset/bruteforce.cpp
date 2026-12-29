#include "uxs_tests/legacy/rbtree_bruteforce.h"

#include <uxs-legacy/pool_allocator.h>

#include <functional>

namespace {

constexpr std::uint64_t BRUTEFORCE_N = !DEBUG_MODE ? 50000 : 500;

using uxs_testsuite::TestType;

template<typename Ty>
using GlobalPool = uxs::global_pool_allocator<Ty>;

ADD_TEST_CASE_2("1-bruteforce <legacy>", "multiset") {
    uxs_testsuite::rbtree_bruteforce_test<uxs::multiset<TestType, std::less<TestType>, GlobalPool<TestType>>>(
        BRUTEFORCE_N);
}

}  // namespace

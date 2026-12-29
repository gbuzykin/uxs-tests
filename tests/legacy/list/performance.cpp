#include "uxs_testsuite/suite.h"

#include <uxs-legacy/list.h>
#include <uxs-legacy/pool_allocator.h>

#include <array>
#include <limits>
#include <list>

namespace {

constexpr int PERFORMANCE_N_SECS = 5;

template<typename ListType>
double performance(int n_secs) {
    using value_type = typename ListType::value_type;

    static const int loop_count = 100;

    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<std::size_t> d(0, std::numeric_limits<std::size_t>::max());

    ListType l;
    l.resize(100);

    value_type val0 = 10;
    const auto test_func = [&generator, &d, &l, &val0]() {
        for (int i = 0; i < loop_count; ++i) {
            const int act = static_cast<int>(d(generator) % 83);
            if (act >= 0 && act < 10) {
                l.emplace(std::next(l.begin(), d(generator) % (l.size() + 1)), val0);
            } else if (act >= 10 && act < 20) {
                const std::size_t n = d(generator) % (l.size() + 1);
                const std::size_t count = 1 + d(generator) % 5;
                const std::array<value_type, 10> vals = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
                l.insert(std::next(l.begin(), n), vals.begin(), vals.begin() + count);
            } else if (act >= 20 && act < 30) {
                if (!l.empty()) { l.erase(std::next(l.begin(), d(generator) % l.size())); }
            } else if (act >= 30 && act < 40) {
                if (!l.empty()) {
                    const std::size_t n = d(generator) % l.size();
                    const std::size_t count = 1 + d(generator) % (l.size() - n);
                    l.erase(std::next(l.begin(), n), std::next(l.begin(), n + count));
                }
            } else if (act >= 40 && act < 50) {
                l.emplace_back(val0);
            } else if (act >= 50 && act < 60) {
                if (!l.empty()) { l.pop_back(); }
            } else if (act >= 60 && act < 70) {
                l.emplace_front(val0);
            } else if (act >= 70 && act < 80) {
                if (!l.empty()) { l.pop_front(); }
            } else if (act == 80) {
                l.clear();
            } else if (act == 81) {
                l.resize(d(generator) % 100);
            } else if (act == 82) {
                l.resize(d(generator) % 100, val0);
            }
        }
    };

    return uxs_testsuite::measure_performance(n_secs, test_func) / loop_count;
}

using uxs_testsuite::TestType;

template<typename Ty>
using Pool = uxs::pool_allocator<Ty>;

template<typename Ty>
using GlobalPool = uxs::global_pool_allocator<Ty>;

#define ADD_LIST_TEST_CASE(...) \
    ADD_TEST_CASE_2("2-performance <legacy>", #__VA_ARGS__) { \
        const double result = performance<uxs::__VA_ARGS__>(PERFORMANCE_N_SECS); \
        uxs_testsuite::TestSystem::instance().set_result(result); \
    } \
    static_assert(true, "")

#define ADD_LIST_TEST_CASE_STL(...) \
    ADD_TEST_CASE_2("2-performance <legacy>", #__VA_ARGS__) { \
        const double result = performance<std::__VA_ARGS__>(PERFORMANCE_N_SECS); \
        uxs_testsuite::TestSystem::instance().set_result(result, "STL"); \
    } \
    static_assert(true, "")

ADD_LIST_TEST_CASE(list<TestType>);
ADD_LIST_TEST_CASE(list<TestType, Pool<TestType>>);
ADD_LIST_TEST_CASE(list<TestType, GlobalPool<TestType>>);
ADD_LIST_TEST_CASE(list<int>);
ADD_LIST_TEST_CASE(list<int, Pool<int>>);
ADD_LIST_TEST_CASE(list<int, GlobalPool<int>>);

ADD_LIST_TEST_CASE_STL(list<TestType>);
ADD_LIST_TEST_CASE_STL(list<TestType, Pool<TestType>>);
ADD_LIST_TEST_CASE_STL(list<TestType, GlobalPool<TestType>>);
ADD_LIST_TEST_CASE_STL(list<int>);
ADD_LIST_TEST_CASE_STL(list<int, Pool<int>>);
ADD_LIST_TEST_CASE_STL(list<int, GlobalPool<int>>);

}  // namespace

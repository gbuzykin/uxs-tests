#include "uxs_testsuite/suite.h"

#include <uxs-legacy/list.h>
#include <uxs-legacy/pool_allocator.h>

#include <cmath>
#include <limits>
#include <list>
#include <random>

using namespace uxs_testsuite;

namespace {

const int perf_N_secs = 5;

template<typename ListType>
int perf(int n_secs) {
    using value_type = typename ListType::value_type;

    static const int loop_count = 100;

    auto& generator = get_random_generator().generator;
    std::uniform_int_distribution<size_t> d(0, std::numeric_limits<size_t>::max());

    ListType l;
    value_type val0 = 10;
    const auto test_func = [&generator, &d, &l, &val0]() {
        for (int i = 0; i < loop_count; ++i) {
            const int act = static_cast<int>(d(generator) % 83);
            if (act >= 0 && act < 10) {
                l.emplace(std::next(l.begin(), d(generator) % (l.size() + 1)), val0);
            } else if (act >= 10 && act < 20) {
                const size_t n = d(generator) % (l.size() + 1);
                const size_t count = 1 + d(generator) % 5;
                const value_type val[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
                l.insert(std::next(l.begin(), n), val, val + count);
            } else if (act >= 20 && act < 30) {
                if (!l.empty()) { l.erase(std::next(l.begin(), d(generator) % l.size())); }
            } else if (act >= 30 && act < 40) {
                if (!l.empty()) {
                    const size_t n = d(generator) % l.size();
                    const size_t count = 1 + d(generator) % (l.size() - n);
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

    return static_cast<int>(measure_performance(n_secs, test_func) / loop_count);
}

ADD_TEST_CASE("2-perf <legacy>", "list:T", []() { return perf<uxs::list<T>>(perf_N_secs); });
ADD_TEST_CASE("2-perf <legacy>", "list:T:global_pool_allocator",
              ([]() { return perf<uxs::list<T, uxs::global_pool_allocator<T>>>(perf_N_secs); }));
ADD_TEST_CASE("2-perf <legacy>", "list:T:pool_allocator",
              ([]() { return perf<uxs::list<T, uxs::pool_allocator<T>>>(perf_N_secs); }));
ADD_TEST_CASE("2-perf <legacy>", "list:int", []() { return perf<uxs::list<int>>(perf_N_secs); });
ADD_TEST_CASE("2-perf <legacy>", "list:int:global_pool_allocator",
              ([]() { return perf<uxs::list<int, uxs::global_pool_allocator<int>>>(perf_N_secs); }));
ADD_TEST_CASE("2-perf <legacy>", "list:int:pool_allocator",
              ([]() { return perf<uxs::list<int, uxs::pool_allocator<int>>>(perf_N_secs); }));
ADD_TEST_CASE("2-perf <legacy>", "<STL> list:T", []() { return perf<std::list<T>>(perf_N_secs); });
ADD_TEST_CASE("2-perf <legacy>", "<STL> list:T:global_pool_allocator",
              ([]() { return perf<std::list<T, uxs::global_pool_allocator<T>>>(perf_N_secs); }));
ADD_TEST_CASE("2-perf <legacy>", "<STL> list:T:pool_allocator",
              ([]() { return perf<std::list<T, uxs::pool_allocator<T>>>(perf_N_secs); }));
ADD_TEST_CASE("2-perf <legacy>", "<STL> list:int", []() { return perf<std::list<int>>(perf_N_secs); });
ADD_TEST_CASE("2-perf <legacy>", "<STL> list:int:global_pool_allocator",
              ([]() { return perf<std::list<int, uxs::global_pool_allocator<int>>>(perf_N_secs); }));
ADD_TEST_CASE("2-perf <legacy>", "<STL> list:int:pool_allocator",
              ([]() { return perf<std::list<int, uxs::pool_allocator<int>>>(perf_N_secs); }));

}  // namespace

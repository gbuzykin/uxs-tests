#include "uxs_testsuite/suite.h"

#include <uxs-legacy/vector.h>

#include <cmath>
#include <limits>
#include <random>
#include <vector>

using namespace uxs_testsuite;

namespace {

const int perf_N_secs = 5;

template<typename VecType>
int perf(int n_secs) {
    using value_type = typename VecType::value_type;

    static const int loop_count = 100;

    auto& generator = get_random_generator().generator;
    std::uniform_int_distribution<size_t> d(0, std::numeric_limits<size_t>::max());

    VecType v;
    value_type val0 = 10;
    const auto test_func = [&generator, &d, &v, &val0]() {
        for (int i = 0; i < loop_count; ++i) {
            const int act = static_cast<int>(d(generator) % 64);
            if (act >= 0 && act < 10) {
                v.emplace(v.begin() + d(generator) % (v.size() + 1), val0);
            } else if (act >= 10 && act < 20) {
                const size_t n = d(generator) % (v.size() + 1);
                const size_t count = 1 + static_cast<int>(d(generator) % 5);
                const value_type val[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
                v.insert(v.begin() + n, val, val + count);
            } else if (act >= 20 && act < 30) {
                if (!v.empty()) { v.erase(v.begin() + d(generator) % v.size()); }
            } else if (act >= 30 && act < 40) {
                if (!v.empty()) {
                    const size_t n = d(generator) % v.size();
                    const size_t count = 1 + d(generator) % (v.size() - n);
                    v.erase(v.begin() + n, v.begin() + n + count);
                }
            } else if (act >= 40 && act < 50) {
                v.emplace_back(val0);
            } else if (act >= 50 && act < 60) {
                if (!v.empty()) { v.pop_back(); }
            } else if (act == 60) {
                v.shrink_to_fit();
            } else if (act == 61) {
                v.clear();
            } else if (act == 62) {
                v.resize(d(generator) % 100);
            } else if (act == 63) {
                v.resize(d(generator) % 100, val0);
            }
        }
    };

    return static_cast<int>(measure_performance(n_secs, test_func) / loop_count);
}

ADD_TEST_CASE("2-perf <legacy>", "vector:T", []() { return perf<uxs::vector<T>>(perf_N_secs); });
ADD_TEST_CASE("2-perf <legacy>", "vector:int", []() { return perf<uxs::vector<int>>(perf_N_secs); });
ADD_TEST_CASE("2-perf <legacy>", "vector:char", []() { return perf<uxs::vector<char>>(perf_N_secs); });
ADD_TEST_CASE("2-perf <legacy>", "<STL> vector:T", []() { return perf<std::vector<T>>(perf_N_secs); });
ADD_TEST_CASE("2-perf <legacy>", "<STL> vector:int", []() { return perf<std::vector<int>>(perf_N_secs); });
ADD_TEST_CASE("2-perf <legacy>", "<STL> vector:char", []() { return perf<std::vector<char>>(perf_N_secs); });

}  // namespace

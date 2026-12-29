#include "uxs_testsuite/suite.h"

#include <uxs-legacy/vector.h>

#include <array>
#include <limits>
#include <vector>

namespace {

constexpr int PERFORMANCE_N_SECS = 5;

template<typename VecType>
double performance(int n_secs) {
    using value_type = typename VecType::value_type;

    static const int loop_count = 100;

    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<std::size_t> d(0, std::numeric_limits<std::size_t>::max());

    VecType v;
    v.resize(100);

    value_type val0 = 10;
    const auto test_func = [&generator, &d, &v, &val0]() {
        for (int i = 0; i < loop_count; ++i) {
            const int act = static_cast<int>(d(generator) % 64);
            if (act >= 0 && act < 10) {
                v.emplace(v.begin() + d(generator) % (v.size() + 1), val0);
            } else if (act >= 10 && act < 20) {
                const std::size_t n = d(generator) % (v.size() + 1);
                const std::size_t count = 1 + static_cast<int>(d(generator) % 5);
                const std::array<value_type, 10> vals = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
                v.insert(v.begin() + n, vals.begin(), vals.begin() + count);
            } else if (act >= 20 && act < 30) {
                if (!v.empty()) { v.erase(v.begin() + d(generator) % v.size()); }
            } else if (act >= 30 && act < 40) {
                if (!v.empty()) {
                    const std::size_t n = d(generator) % v.size();
                    const std::size_t count = 1 + d(generator) % (v.size() - n);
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

    return uxs_testsuite::measure_performance(n_secs, test_func) / loop_count;
}

using uxs_testsuite::TestType;

#define ADD_VECTOR_TEST_CASE(...) \
    ADD_TEST_CASE_2("2-performance <legacy>", #__VA_ARGS__) { \
        const double result = performance<uxs::__VA_ARGS__>(PERFORMANCE_N_SECS); \
        uxs_testsuite::TestSystem::instance().set_result(result); \
    } \
    static_assert(true, "")

#define ADD_VECTOR_TEST_CASE_STL(...) \
    ADD_TEST_CASE_2("2-performance <legacy>", #__VA_ARGS__) { \
        const double result = performance<std::__VA_ARGS__>(PERFORMANCE_N_SECS); \
        uxs_testsuite::TestSystem::instance().set_result(result, "STL"); \
    } \
    static_assert(true, "")

ADD_VECTOR_TEST_CASE(vector<TestType>);
ADD_VECTOR_TEST_CASE(vector<int>);
ADD_VECTOR_TEST_CASE(vector<char>);
ADD_VECTOR_TEST_CASE_STL(vector<TestType>);
ADD_VECTOR_TEST_CASE_STL(vector<int>);
ADD_VECTOR_TEST_CASE_STL(vector<char>);

}  // namespace

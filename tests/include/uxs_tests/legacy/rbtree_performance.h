#pragma once

#include "uxs_testsuite/suite.h"

#include <vector>

namespace uxs_testsuite {

template<typename SetType>
double performance_insert(int n_secs) {
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<int> d(0, 499);

    SetType s;
    std::vector<int> v;
    v.reserve(1000);
    for (int i = 0; i < 1000; ++i) { v.push_back(d(generator)); }

    const auto test_func = [&s, &v]() {
        s.clear();
        for (int val : v) { s.emplace(val); }
    };

    return uxs_testsuite::measure_performance(n_secs, test_func);
}

template<typename SetType>
double performance_forward(int n_secs) {
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<int> d(0, 499);

    SetType s;
    for (int i = 0; i < 1000; ++i) { s.emplace(d(generator)); }

    std::int64_t counter = 0;
    const auto test_func = [&s, &counter]() {
        for (auto it = s.begin(); it != s.end(); ++it) { counter += static_cast<int>(*it); }
    };

    const double result = uxs_testsuite::measure_performance(n_secs, test_func);
    uxs_testsuite::use_variable(counter);
    return result;
}

template<typename SetType>
double performance_backward(int n_secs) {
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<int> d(0, 499);

    SetType s;
    for (int i = 0; i < 1000; ++i) { s.emplace(d(generator)); }

    std::int64_t counter = 0;
    const auto test_func = [&s, &counter]() {
        for (auto it = s.rbegin(); it != s.rend(); ++it) { counter += static_cast<int>(*it); }
    };

    const double result = uxs_testsuite::measure_performance(n_secs, test_func);
    uxs_testsuite::use_variable(counter);
    return result;
}

template<typename SetType>
double performance_find(int n_secs) {
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<int> d(0, 499);

    SetType s;
    std::vector<int> v;
    v.reserve(1000);
    for (int i = 0; i < 1000; ++i) {
        s.emplace(d(generator));
        v.push_back(d(generator));
    }

    std::int64_t counter = 0;
    const auto test_func = [&s, &v, &counter]() {
        for (int val : v) {
            const auto lower = s.lower_bound(val);
            const auto upper = s.upper_bound(val);
            const auto range = s.equal_range(val);

            counter += lower != s.end() ? static_cast<int>(*lower) : 0;
            counter += upper != s.end() ? static_cast<int>(*upper) : 0;
            counter += range.first != s.end() ? static_cast<int>(*range.first) : 0;
            counter += range.second != s.end() ? static_cast<int>(*range.second) : 0;
        }
    };

    const double result = uxs_testsuite::measure_performance(n_secs, test_func);
    uxs_testsuite::use_variable(counter);
    return result;
}

template<typename SetType>
double performance_mixed(int n_secs) {
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<int> d(0, 499);

    SetType s;
    std::vector<int> v1;
    std::vector<int> v2;
    v1.reserve(1000);
    v2.reserve(1000);
    for (int i = 0; i < 1000; ++i) {
        v1.push_back(d(generator));
        v2.push_back(d(generator));
    }

    std::int64_t counter = 0;
    const auto test_func = [&s, &v1, &v2, &counter]() {
        s.clear();
        for (int i = 0; i < 1000; ++i) { s.emplace(v1[i]); }

        for (int i = 0; i < 30; ++i) {
            for (auto it = s.begin(); it != s.end(); ++it) { counter += static_cast<int>(*it); }
            for (auto it = s.rbegin(); it != s.rend(); ++it) { counter += static_cast<int>(*it); }
        }

        for (int i = 0; i < 1000; ++i) {
            const int val = v2[i];

            const auto lower = s.lower_bound(val);
            const auto upper = s.upper_bound(val);
            const auto range = s.equal_range(val);

            counter += lower != s.end() ? static_cast<int>(*lower) : 0;
            counter += upper != s.end() ? static_cast<int>(*upper) : 0;
            counter += range.first != s.end() ? static_cast<int>(*range.first) : 0;
            counter += range.second != s.end() ? static_cast<int>(*range.second) : 0;

            s.erase(lower, upper);
        }
    };

    const double result = uxs_testsuite::measure_performance(n_secs, test_func);
    uxs_testsuite::use_variable(counter);
    return result;
}

}  // namespace uxs_testsuite

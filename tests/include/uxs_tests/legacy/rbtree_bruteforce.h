#pragma once

#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>
#include <uxs-legacy/set.h>

#include <set>

namespace uxs_testsuite {

template<typename SetType>
void rbtree_bruteforce_test(std::uint64_t iter_count) {
    using value_type = typename SetType::value_type;
    using key_compare = typename SetType::key_compare;
    using allocator_type = typename SetType::allocator_type;

    using RefSetType =
        typename std::conditional<std::is_same<SetType, uxs::set<value_type, key_compare, allocator_type>>::value,
                                  std::set<value_type>, std::multiset<value_type>>::type;

    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<int> d(0, 499);

    int progress = -1;
    for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
        uxs_testsuite::print_progress(iter, iter_count, progress);

        SetType s;
        SetType s1;
        SetType s2;
        SetType s3;
        RefSetType s_ref;

        for (int i = 0; i < 100; ++i) { s1.emplace(d(generator)); }
        for (int i = 0; i < 1100; ++i) { s2.emplace(d(generator)); }
        for (int i = 0; i < 1000; ++i) {
            int val = d(generator);
            s3.emplace(val);
            s_ref.emplace(val);
            CHECK(s3, s_ref);
        }

        s = s1;
        s = s2;
        s = s3;
        CHECK(s, s_ref);

        s = decltype(s)();
        CHECK_EMPTY(s);

        s = s3;

        for (int i = 0; i < 250; ++i) {
            const int val = d(generator);

            const auto lower = s.lower_bound(val);
            const auto upper = s.upper_bound(val);
            const auto range = s.equal_range(val);

            VERIFY(lower == range.first);
            VERIFY(upper == range.second);

            const auto lower_ref = s_ref.lower_bound(val);
            const auto upper_ref = s_ref.upper_bound(val);
            VERIFY(s.count(val) == s_ref.count(val));

            const auto n_lower = std::distance(s.begin(), lower);
            const auto n_upper = std::distance(s.begin(), upper);
            VERIFY(n_lower == std::distance(s_ref.begin(), lower_ref));
            VERIFY(n_upper == std::distance(s_ref.begin(), upper_ref));

            auto it = s.find(val);
            auto it_ref = s_ref.find(val);
            const auto n_it = std::distance(s.begin(), it);
            if (it != s.end()) {
                VERIFY(n_it >= n_lower && n_it < n_upper);
            } else {
                VERIFY(it_ref == s_ref.end());
            }

            if ((lower != s.end()) && (lower == upper)) {
                it = s.erase(lower);
            } else {
                it = s.erase(lower, upper);
            }

            if ((lower_ref != s_ref.end()) && (lower_ref == upper_ref)) {
                it_ref = s_ref.erase(lower_ref);
            } else {
                it_ref = s_ref.erase(lower_ref, upper_ref);
            }

            VERIFY(std::distance(s.begin(), it) == std::distance(s_ref.begin(), it_ref));
            CHECK(s, s_ref);
        }

        VERIFY(s.empty() == s_ref.empty());

        for (int i = 0; i < 500; ++i) {
            const int val = d(generator);
            VERIFY(s.erase(val) == s_ref.erase(val));
            CHECK(s, s_ref);
        }

        VERIFY(s.empty() == s_ref.empty());

        while (!s_ref.empty()) {
            const int val = d(generator);
            auto it = s.lower_bound(val);
            if (it != s.end()) { it = s.erase(it); }

            auto it_ref = s_ref.lower_bound(val);
            if (it_ref != s_ref.end()) { it_ref = s_ref.erase(it_ref); }

            VERIFY(std::distance(s.begin(), it) == std::distance(s_ref.begin(), it_ref));
            CHECK(s, s_ref);
        }
    }
}

}  // namespace uxs_testsuite

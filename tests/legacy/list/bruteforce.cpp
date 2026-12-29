#include "uxs_tests/legacy/list_tests.h"

#include <uxs-legacy/pool_allocator.h>

#include <iterator>
#include <limits>
#include <list>

namespace {

constexpr std::uint64_t BRUTEFORCE_N = !DEBUG_MODE ? 500000000 : 5000000;

template<typename ListType>
void list_test(std::uint64_t iter_count) {
    using value_type = typename ListType::value_type;

    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<int> d(0, std::numeric_limits<int>::max());

    ListType l;
    std::list<value_type> l_ref;
    l.resize(100);
    l_ref.resize(100);

    const char* op_tag = "";

    int progress = -1;
    for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
        uxs_testsuite::print_progress(iter, iter_count, progress);

        const int act = d(generator) % 83;
        if (act >= 0 && act < 10) {
            op_tag = "emplace";

            const std::size_t n = d(generator) % (l.size() + 1);
            const int val = d(generator) % 100;
            const auto l_res = l.emplace(std::next(l.begin(), n), val);
            const auto ref_res = l_ref.emplace(std::next(l_ref.begin(), n), val);
            VERIFY(std::distance(l.begin(), l_res) == std::distance(l_ref.begin(), ref_res));
        } else if (act >= 10 && act < 20) {
            op_tag = "insert range";

            const std::size_t n = d(generator) % (l.size() + 1);
            const std::size_t count = 1 + d(generator) % 5;

            value_type val[10];
            for (std::size_t i = 0; i < count; ++i) { val[i] = value_type(d(generator) % 100); }

            const auto l_res = l.insert(std::next(l.begin(), n), val, val + count);
            const auto ref_res = l_ref.insert(std::next(l_ref.begin(), n), val, val + count);
            VERIFY(std::distance(l.begin(), l_res) == std::distance(l_ref.begin(), ref_res));
        } else if (act >= 20 && act < 30) {
            if (!l.empty()) {
                op_tag = "erase";

                const std::size_t n = d(generator) % l.size();
                const auto l_res = l.erase(std::next(l.begin(), n));
                const auto ref_res = l_ref.erase(std::next(l_ref.begin(), n));
                VERIFY(std::distance(l.begin(), l_res) == std::distance(l_ref.begin(), ref_res));
            }
        } else if (act >= 30 && act < 40) {
            if (!l.empty()) {
                op_tag = "erase range";

                const std::size_t n = d(generator) % (1 + l.size());
                const std::size_t count = d(generator) % (1 + l.size() - n);
                const auto l_res = l.erase(std::next(l.begin(), n), std::next(l.begin(), n + count));
                const auto ref_res = l_ref.erase(std::next(l_ref.begin(), n), std::next(l_ref.begin(), n + count));
                VERIFY(std::distance(l.begin(), l_res) == std::distance(l_ref.begin(), ref_res));
            }
        } else if (act >= 40 && act < 50) {
            op_tag = "emplace back";

            const int val = d(generator) % 100;
            l.emplace_back(val);
            l_ref.emplace_back(val);
        } else if (act >= 50 && act < 60) {
            if (!l.empty()) {
                op_tag = "pop back";

                l.pop_back();
                l_ref.pop_back();
            }
        } else if (act >= 60 && act < 70) {
            op_tag = "emplace front";

            const int val = d(generator) % 100;
            l.emplace_front(val);
            l_ref.emplace_front(val);
        } else if (act >= 70 && act < 80) {
            if (!l.empty()) {
                op_tag = "pop front";

                l.pop_front();
                l_ref.pop_front();
            }
        } else if (act == 80) {
            op_tag = "clear";

            l.clear();
            l_ref.clear();
        } else if (act == 81) {
            const std::size_t sz = d(generator) % 100;

            op_tag = l.size() < sz ? "resize grow default" : "resize trim default";

            l.resize(sz);
            l_ref.resize(sz);
        } else if (act == 82) {
            const std::size_t sz = d(generator) % 100;

            op_tag = l.size() < sz ? "resize grow" : "resize trim";

            const int val = d(generator) % 100;
            l.resize(sz, val);
            l_ref.resize(sz, val);
        }

        CHECK_WITH_TAG(op_tag, l, l_ref);
        if (!l.empty()) { VERIFY((l.front() == l_ref.front()) && (l.back() == l_ref.back())); }
    }
}

using uxs_testsuite::TestType;

template<typename Ty>
using GlobalPool = uxs::global_pool_allocator<Ty>;

ADD_TEST_CASE_2("1-bruteforce <legacy>", "list") { list_test<uxs::list<TestType, GlobalPool<TestType>>>(BRUTEFORCE_N); }

ADD_TEST_CASE_2("1-bruteforce <legacy>", "list") {
    const std::uint64_t iter_count = BRUTEFORCE_N / 100000;
    uxs_testsuite::TestAllocator<void> al;
    uxs::list<TestType, uxs_testsuite::TestAllocator<TestType>> l{al};

    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<int> d(0, std::numeric_limits<int>::max());

    int progress = -1;
    for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
        uxs_testsuite::print_progress(iter, iter_count, progress);

        l.clear();
        for (int i = 0; i < 100000; ++i) { l.emplace_back(d(generator) % 100000); }

        l.sort();

        int i = 1;
        for (auto it = std::next(l.begin()); it != l.end(); ++it, ++i) { VERIFY(!(*it < *std::prev(it))); }
        VERIFY(i == 100000);
    }
}

}  // namespace

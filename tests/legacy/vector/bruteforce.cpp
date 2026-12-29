#include "uxs_tests/dynarray_tests.h"

#include <uxs-legacy/vector.h>

#include <limits>
#include <vector>

namespace {

constexpr std::uint64_t BRUTEFORCE_N = !DEBUG_MODE ? 500000000 : 5000000;

template<typename VecType>
void vector_test(std::uint64_t iter_count) {
    using value_type = typename VecType::value_type;

    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<int> d(0, std::numeric_limits<int>::max());

    VecType v;
    std::vector<value_type> v_ref;
    v.resize(100);
    v_ref.resize(100);

    const char* op_tag = "";

    int progress = -1;
    for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
        uxs_testsuite::print_progress(iter, iter_count, progress);

        const int act = d(generator) % 65;
        if (act >= 0 && act < 10) {
            op_tag = "emplace";

            const std::size_t n = d(generator) % (v.size() + 1);
            const int val = static_cast<int>(d(generator) % 100);
            const auto t_res = v.emplace(v.begin() + n, val);
            const auto ref_res = v_ref.emplace(v_ref.begin() + n, val);
            VERIFY(std::distance(v.begin(), t_res) == std::distance(v_ref.begin(), ref_res));
        } else if (act >= 10 && act < 20) {
            op_tag = "insert range";

            const std::size_t n = d(generator) % (v.size() + 1);
            const std::size_t count = 1 + d(generator) % 5;

            value_type val[10];
            for (std::size_t i = 0; i < count; ++i) { val[i] = value_type(d(generator) % 100); }

            const auto t_res = v.insert(v.begin() + n, val, val + count);
            const auto ref_res = v_ref.insert(v_ref.begin() + n, val, val + count);
            VERIFY(std::distance(v.begin(), t_res) == std::distance(v_ref.begin(), ref_res));
        } else if (act >= 20 && act < 30) {
            if (!v.empty()) {
                op_tag = "erase";

                const std::size_t n = d(generator) % v.size();
                const auto t_res = v.erase(v.begin() + n);
                const auto ref_res = v_ref.erase(v_ref.begin() + n);
                VERIFY(std::distance(v.begin(), t_res) == std::distance(v_ref.begin(), ref_res));
            }
        } else if (act >= 30 && act < 40) {
            if (!v.empty()) {
                op_tag = "erase range";

                const std::size_t n = d(generator) % (v.size() + 1);
                const std::size_t count = d(generator) % (v.size() + 1 - n);
                const auto t_res = v.erase(v.begin() + n, v.begin() + n + count);
                const auto ref_res = v_ref.erase(v_ref.begin() + n, v_ref.begin() + n + count);
                VERIFY(std::distance(v.begin(), t_res) == std::distance(v_ref.begin(), ref_res));
            }
        } else if (act >= 40 && act < 50) {
            op_tag = "emplace back";

            const int val = static_cast<int>(d(generator) % 100);
            v.emplace_back(val);
            v_ref.emplace_back(val);
        } else if (act >= 50 && act < 60) {
            if (!v.empty()) {
                op_tag = "pop back";

                v.pop_back();
                v_ref.pop_back();
            }
        } else if (act == 60) {
            op_tag = "shrink to fit";

            v.shrink_to_fit();
            v_ref.shrink_to_fit();
            VERIFY(v.capacity() - v.size() <= 1);
        } else if (act == 61) {
            op_tag = "clear";

            v.clear();
            v_ref.clear();
        } else if (act == 62) {
            op_tag = "tidy";

            v.clear();
            v.shrink_to_fit();
            v_ref.clear();
            v_ref.shrink_to_fit();
            VERIFY(v.size() == 0);
            VERIFY(v.capacity() == 0);
        } else if (act == 63) {
            const std::size_t sz = d(generator) % 100;

            op_tag = v.size() < sz ? "resize grow default" : "resize trim default";

            v.resize(sz);
            v_ref.resize(sz);
        } else if (act == 64) {
            const std::size_t sz = d(generator) % 100;

            op_tag = v.size() < sz ? "resize grow" : "resize trim";

            const int val = static_cast<int>(d(generator) % 100);
            v.resize(sz, val);
            v_ref.resize(sz, val);
        }

        CHECK_WITH_TAG(op_tag, v, v_ref);

        if (!v.empty()) {
            VERIFY((v[0] == v_ref[0]) && (v[v.size() - 1] == v_ref[v_ref.size() - 1]));
            VERIFY((v.front() == v_ref.front()) && (v.back() == v_ref.back()));
        }
    }
}

using uxs_testsuite::TestType;

ADD_TEST_CASE_2("1-bruteforce <legacy>", "vector") { vector_test<uxs::vector<TestType>>(BRUTEFORCE_N); }

}  // namespace

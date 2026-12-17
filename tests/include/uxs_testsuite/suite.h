#pragma once

#include "allocators.h"  // IWYU pragma: keep
#include "types.h"       // IWYU pragma: keep

#include "util/functional.h"  // IWYU pragma: keep

#include <uxs/format.h>  // IWYU pragma: keep

#include <chrono>
#include <random>

#define TOKENPASTE(x, y)  x##y
#define TOKENPASTE2(x, y) TOKENPASTE(x, y)

#define ADD_TEST_CASE(cat, group, fn) \
    static uxs_testsuite::TestCase TOKENPASTE2(g_test_case_, __LINE__)(cat, group, __FILE__, __LINE__, fn)

#define VERIFY(...) \
    do { \
        if (!(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, #__VA_ARGS__)); \
        } \
    } while (false)

namespace uxs_testsuite {

template<typename Ty, typename = void>
struct is_defined : std::false_type {};
template<typename Ty>
struct is_defined<Ty, std::void_t<typename Ty::type>> : std::true_type {};

using curr_clock_t = std::chrono::high_resolution_clock;

template<class Rep, class Period>
double as_sec(const std::chrono::duration<Rep, Period>& d) {
    using namespace std::chrono;
    return duration_cast<duration<double>>(d).count();
}

template<class Rep, class Period>
double as_picosec(const std::chrono::duration<Rep, Period>& d) {
    using namespace std::chrono;
    return duration_cast<duration<double, std::pico>>(d).count();
}

template<typename Func, typename... Ts>
double measure_performance(int n_secs, const Func& test_func, const Ts&... params) {
    bool is_estimating = true;
    int estimated_loop_count = 0;
    int n_loop = 0;
    auto start_time = curr_clock_t::now();
    while (true) {
        test_func(params...);
        ++n_loop;
        if (is_estimating) {
            const auto current_time = curr_clock_t::now();
            const double duration = as_sec(current_time - start_time);
            if (duration >= 0.1) {
                is_estimating = false;
                estimated_loop_count = static_cast<int>(std::ceil((n_loop / duration) * n_secs));
                n_loop = 0;
                start_time = current_time;
            }
        } else if (n_loop == estimated_loop_count) {
            break;
        }
    }
    return as_picosec(curr_clock_t::now() - start_time) / estimated_loop_count;
}

struct TestSuiteSettings {
    std::vector<std::string_view> include_test_category;
    std::vector<std::string_view> exclude_test_category;
    std::vector<std::string_view> include_test_group;
    std::vector<std::string_view> exclude_test_group;
    unsigned proc_num = 1;
    bool verbose = false;
    std::string testdata_path;
};

struct RandomGenerator {
    std::random_device rd;
    std::seed_seq seed;
    std::default_random_engine generator;
    RandomGenerator() : seed{rd(), rd(), rd(), rd(), rd()}, generator(seed) {}
};

struct TestCase {
    static const TestCase* first_avail;
    const TestCase* next_avail;
    TestCase(std::string_view category, std::string_view group, std::string_view file_name, unsigned line,
             int (*fn)()) noexcept
        : next_avail(first_avail), category(category), group(group), file_name(file_name), line(line), test(fn) {
        first_avail = this;
    }
    std::string_view category;
    std::string_view group;
    std::string_view file_name;
    unsigned line;
    int (*test)();
};

const TestSuiteSettings& get_settings() noexcept;
RandomGenerator& get_random_generator() noexcept;
void use_variable(int64_t& v) noexcept;
std::string report_error(const char* file, int line, const char* msg);

}  // namespace uxs_testsuite

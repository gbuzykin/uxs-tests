#pragma once

#include "test_allocators.h"  // IWYU pragma: keep
#include "test_types.h"       // IWYU pragma: keep

#include <uxs/db/value.h>
#include <uxs/format.h>  // IWYU pragma: keep
#include <uxs/span.h>
#include <uxs/string_view.h>
#include <uxs/type_traits.h>
#include <uxs/utility.h>

#include <chrono>
#include <cmath>
#include <random>
#include <ratio>

#define TOKEN_CAT_(x, y) x##y
#define TOKEN_CAT(x, y)  TOKEN_CAT_(x, y)

#if defined(NDEBUG)
constexpr bool DEBUG_MODE = false;
#else   // defined(NDEBUG)
constexpr bool DEBUG_MODE = true;
#endif  // defined(NDEBUG)

#define ADD_TEST_CASE_2(cat, group) \
    static void TOKEN_CAT(g_test_case_func_, __LINE__)(); \
    static const uxs_testsuite::TestCase TOKEN_CAT(g_test_case_, __LINE__)(cat, group, __FILE__, __LINE__, \
                                                                           TOKEN_CAT(g_test_case_func_, __LINE__)); \
    static void TOKEN_CAT(g_test_case_func_, __LINE__)()

#define ADD_TEST_CASE(cat, group, fn) \
    ADD_TEST_CASE_2(cat, group) { fn(); } \
    static_assert(true, "")

#define VERIFY(...) \
    do { \
        if (!(__VA_ARGS__)) { \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, #__VA_ARGS__)); \
        } \
    } while (false)

#define STATIC_VERIFY(...) static_assert(__VA_ARGS__, "")

namespace uxs_testsuite {

using Clock = std::chrono::high_resolution_clock;

template<class Rep, class Period>
double as_sec(const std::chrono::duration<Rep, Period>& d) {
    return std::chrono::duration_cast<std::chrono::duration<double>>(d).count();
}

template<class Rep, class Period>
double as_nanosec(const std::chrono::duration<Rep, Period>& d) {
    return std::chrono::duration_cast<std::chrono::duration<double, std::nano>>(d).count();
}

template<typename Func, typename... Ts>
double measure_performance(int n_secs, const Func& test_func, const Ts&... params) {
    bool is_estimating = true;
    int estimated_loop_count = 0;
    int n_loop = 0;
    auto start_time = Clock::now();
    while (true) {
        test_func(params...);
        ++n_loop;
        if (is_estimating) {
            const double duration = as_sec(Clock::now() - start_time);
            if (duration >= 0.1) {
                is_estimating = false;
                estimated_loop_count = static_cast<int>(std::ceil((n_loop / duration) * n_secs));
                n_loop = 0;
                start_time = Clock::now();
            }
        } else if (n_loop == estimated_loop_count) {
            break;
        }
    }
    return as_nanosec(Clock::now() - start_time) / estimated_loop_count;
}

inline void print_progress(std::uint64_t iter, std::uint64_t iter_count, int& progress) {
    if (iter == iter_count - 1) { uxs::print("      \b\b\b\b\b\b").flush(); }
    const int prev_percent = progress;
    progress = static_cast<int>((1000 * iter) / (iter_count - 1));
    if (progress != prev_percent) { uxs::print("{:3}.{}%\b\b\b\b\b\b", progress / 10, progress % 10).flush(); }
}

class TestResultValue {
 private:
    struct destroy_func {
        template<typename Ty>
        void operator()(Ty& x) const {
            x.~Ty();
        }
    };

    struct construct_move_func {
        TestResultValue& v;
        template<typename Ty>
        void operator()(Ty& x) const {
            ::new (&v.storage_) Ty(std::move(x));
        }
    };

 public:
    enum class Type { NONE = 0, INTEGER, DOUBLE, STRING };

    TestResultValue() = default;
    TestResultValue(int x) : type_(Type::INTEGER) { ::new (&storage_) int(x); }
    TestResultValue(double x) : type_(Type::DOUBLE) { ::new (&storage_) double(x); }
    TestResultValue(std::string x) : type_(Type::STRING) { ::new (&storage_) std::string(std::move(x)); }

    ~TestResultValue() { visit(destroy_func{}); }

    TestResultValue(TestResultValue&& other) noexcept : type_(other.type_) { other.visit(construct_move_func{*this}); }

    TestResultValue& operator=(TestResultValue&& other) noexcept {
        if (this == &other) { return *this; }
        visit(destroy_func{});
        type_ = other.type_;
        other.visit(construct_move_func{*this});
        return *this;
    }

    Type type() const { return type_; }

    template<typename Ty>
    const Ty& value() const {
        return *reinterpret_cast<const Ty*>(&storage_);
    }

 private:
    template<typename... Ts>
    struct alignas(est::maximum<std::alignment_of<Ts>...>::value) aligned_storage_t {
        std::uint8_t x[est::maximum<est::size_of<Ts>...>::value];
    };

    Type type_ = Type::NONE;
    aligned_storage_t<int, double, std::string> storage_;

    template<typename Ty>
    Ty& value() {
        return *reinterpret_cast<Ty*>(&storage_);
    }

    template<typename Func>
    void visit(Func&& fn) {
        switch (type_) {
            case Type::INTEGER: fn(value<int>()); break;
            case Type::DOUBLE: fn(value<double>()); break;
            case Type::STRING: fn(value<std::string>()); break;
            default: break;
        }
    }
};

class TestSystem {
 public:
    explicit TestSystem(uxs::db::value settings);
    virtual ~TestSystem();

    static TestSystem& instance() { return *system_; }

    template<typename TestSystemTy>
    static int create(est::span<const char*> cli_args) {
        uxs::db::value settings;
        const int result = load_settings(cli_args, settings);
        if (result != 0) { return result; }
        system_ = std::unique_ptr<TestSystemTy>(::new TestSystemTy(std::move(settings)));
        return 0;
    }

    int run_tests();

    std::string get_data_path(std::string_view ref_path) const;
    const uxs::db::value& get_settings() const { return settings_; }
    std::random_device& get_random_device() { return rd_; }
    std::default_random_engine& get_random_generator() { return generator_; }
    void set_result(TestResultValue result, std::string_view tag = {}) noexcept;

 protected:
    virtual int cleanup();

 private:
    struct TestTable;
    struct TestCategory;
    struct TestGroup;
    struct TestResult;

    static std::unique_ptr<TestSystem> system_;

    const uxs::db::value settings_;
    std::random_device rd_;
    std::seed_seq seed_;
    std::default_random_engine generator_;
    std::unique_ptr<TestResult[]> test_results_;
    TestResult* current_test_result_ = nullptr;
    bool print_result_table_ = false;

    unsigned organize_test_cases(TestTable& test_table);
    unsigned perform_test_cases(const TestTable& test_table);
    unsigned run_category_tests(std::string_view title, const TestCategory& category);
    void print_result_table(std::string_view title, const TestCategory& category);

    static int load_settings(est::span<const char*> cli_args, uxs::db::value& settings);
};

struct TestCase {
    using func_ptr_t = void (*)();

    std::string_view category;
    std::string_view group;
    std::string_view file_name;
    unsigned line;
    func_ptr_t test_func;
    static const TestCase* first_avail;
    const TestCase* next_avail;

    explicit TestCase(std::string_view category, std::string_view group, std::string_view file_name, unsigned line,
                      func_ptr_t test_func) noexcept
        : category(category), group(group), file_name(file_name), line(line), test_func(test_func),
          next_avail(first_avail) {
        first_avail = this;
    }

    TestCase(const TestCase&) = delete;
    TestCase& operator=(const TestCase&) = delete;
};

template<typename Ty>
void use_variable(Ty& v) noexcept;
std::string report_error(const char* file, int line, const char* msg);
std::string report_error(const char* file, int line, const char* msg, const char* tag);

}  // namespace uxs_testsuite

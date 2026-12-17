#include "uxs_testsuite/suite.h"

#include <uxs-legacy/pool_allocator.h>
#include <uxs/cli/parser.h>
#include <uxs/common.h>
#include <uxs/dllist.h>
#include <uxs/string_view.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <exception>
#include <map>
#include <set>
#include <vector>

#define XSTR(s) STR(s)
#define STR(s)  #s

using namespace uxs_testsuite;

/*static*/ int64_t T::not_empty_count = 0;
/*static*/ int64_t T::instance_count = 0;

/*static*/ const TestCase* TestCase::first_avail = nullptr;

const std::array<std::pair<std::string_view, std::string_view>, 4> g_category_title{{
    {"", "Sanity Tests"},
    {"bruteforce", "Bruteforce Tests"},
    {"perf", "Performance Tests (ns/iter)"},
    {"info", "Information"},
}};

using TestCategory = std::map<std::string_view, std::vector<const TestCase*>>;
using TestTable = std::map<std::string_view, TestCategory>;

std::unique_ptr<TestSuiteSettings> g_test_suite_settings;
std::unique_ptr<RandomGenerator> g_random_generator;

const TestSuiteSettings& uxs_testsuite::get_settings() noexcept { return *g_test_suite_settings; }

RandomGenerator& uxs_testsuite::get_random_generator() noexcept { return *g_random_generator; }

void uxs_testsuite::use_variable(int64_t& v) noexcept { (void)v; }

std::string uxs_testsuite::report_error(const char* file, int line, const char* msg) {
    char buf[256];
    return std::string(
        buf, std::min(sizeof(buf), static_cast<size_t>(std::snprintf(buf, sizeof(buf), "%s:%d: %s", file, line, msg))));
}

namespace {

int dump_and_destroy_global_pool() {
    int ret = 0;
    auto* desc = uxs::detail::g_global_pool.desc();
    auto* desc0 = desc;
    do {
        size_t free_count = 0;
        auto* node = desc->free.next;
        while (node != &desc->free) {
            ++free_count;
            node = node->next;
        }

        if (!uxs::dllist_is_empty(&desc->partitions)) {
            size_t node_count_per_partition = desc->node_count_per_partition;
            size_t partition_count = 0;
            size_t total_use_count = 0;
            node = desc->partitions.next;
            do {
                ++partition_count;
                total_use_count += static_cast<uxs::detail::pool_part_hdr_t*>(node)->use_count;
                node = node->next;
            } while (node != &desc->partitions);

            if (partition_count != 1 || free_count + total_use_count + 1 != node_count_per_partition) {
                uxs::stdbuf::out().endl();
                uxs::println("------ \033[0;35mWARNING!\033[0m Unallocated objects of size {} and alignment {}",
                             desc->size_and_alignment & 0xffff, desc->size_and_alignment >> 16);
                uxs::println("-- free_count = {}", free_count);
                uxs::println("-- partition_count = {}", partition_count);
                uxs::println("-- total_use_count = {}", total_use_count);
                uxs::println("-- node_count_per_partition = {}", node_count_per_partition);
                ret = -1;
            }
        }

        desc = desc->next_pool;
    } while (desc != desc0);

    uxs::detail::g_global_pool.reset(nullptr);
    return ret;
}

TestTable organize_test_cases(const TestSuiteSettings& settings) {
    TestTable test_table;

    auto is_matched = [](std::string_view name, const std::vector<std::string_view>& tbl) {
        return std::any_of(tbl.begin(), tbl.end(),
                           [name](std::string_view sub) { return name.find(sub) != std::string_view::npos; });
    };

    for (const TestCase* test = TestCase::first_avail; test != nullptr; test = test->next_avail) {
        const bool is_sanity_test = test->category.empty();
        const bool include_category = is_matched(test->category, settings.include_test_category) &&
                                      !is_matched(test->category, settings.exclude_test_category);
        const bool include_group = (settings.include_test_group.empty() ||
                                    is_matched(test->group, settings.include_test_group)) &&
                                   !is_matched(test->group, settings.exclude_test_group);
        if (is_sanity_test /* run sanity tests anyway */ || (include_category && include_group)) {
            auto& tests = test_table[test->category][test->group];
            assert(std::find(tests.begin(), tests.end(), test) == tests.end());
            tests.push_back(test);
        }
    }

    return test_table;
}

std::string_view get_category_title(std::string_view name) {
    for (const auto& sub : g_category_title) {
        if ((sub.first.empty() && name.empty()) ||
            (!sub.first.empty() && name.find(sub.first) != std::string_view::npos)) {
            return sub.second;
        }
    }
    return name;
}

void perform_common_test_cases(const TestSuiteSettings& settings, std::string_view tbl_name,
                               const TestCategory& category) {
    const std::string_view title = get_category_title(tbl_name);
    uxs::stdbuf::out().endl();
    uxs::println("----------- {} -----------", title);
    for (const auto& group : category) {
        uxs::print("-- {} ... ", group.first).flush();
        size_t test_count = group.second.size();
        size_t n_test = 0;
        size_t failure_count = 0;
        const auto start_time = std::chrono::system_clock::now();
        for (const auto* test : group.second) {
            if (settings.verbose) {
                uxs::print("{}:{}", test->file_name, test->line).flush();
                try {
                    VERIFY(test->test() == 0);
                    uxs::println("\033[0;32m - OK!\033[0m");
                } catch (const std::exception& ex) {
                    uxs::println("\033[0;31m - FAILED!\033[0m ({})", ex.what());
                    ++failure_count;
                }
            } else {
                const std::string n_test_str = uxs::format("{}/{}", n_test + 1, test_count);
                uxs::stdbuf::out().write(n_test_str);
                uxs::print("{:\b>{}}", "", n_test_str.size()).flush();
                try {
                    VERIFY(test->test() == 0);
                } catch (const std::exception& ex) {
                    uxs::println("{}:{}\033[0;31m - FAILED!\033[0m ({})", test->file_name, test->line, ex.what());
                    ++failure_count;
                }
            }
            ++n_test;
        }
        const auto finish_time = std::chrono::system_clock::now();
        const int duration = static_cast<int>(std::floor(.5 + as_sec(finish_time - start_time)));
        if (failure_count == 0) {
            uxs::print("\033[0;32mOK!\033[0m");
        } else {
            uxs::print("\033[0;31m{}/{} FAILED!\033[0m", failure_count, test_count);
        }
        if (duration > 0) {
            const int h = duration / 3600;
            const int m = (duration - h * 3600) / 60;
            const int s = duration - h * 3600 - m * 60;
            uxs::print(" (in {}h {}m {}s)", h, m, s);
        }
        uxs::println("                        ");
    }
}

void perform_tabular_test_cases(const TestSuiteSettings& settings, std::string_view tbl_name,
                                const TestCategory& category) {
    std::set<std::string> column_names;
    std::map<std::string, std::map<std::string, int>> table;
    size_t test_count = category.size();
    size_t n = 1;
    const std::string_view title = get_category_title(tbl_name);

    (void)settings;

    uxs::stdbuf::out().endl();

    // Collect table data :

    for (const auto& group : category) {
        const auto& name = group.first;
        if (name.empty() || group.second.empty()) { continue; }
        const auto* test = group.second.front();

        // Extract column tag <...>
        std::string column_tag;
        auto it = name.begin();  // NOLINT(readability-qualified-auto)
        if (*it == '<') {
            column_tag.reserve(32);
            for (++it; it != name.end() && *it != '>'; ++it) { column_tag.push_back(*it); }
            for (++it; it != name.end() && uxs::is_space{}(*it); ++it) {}
        }

        const std::string n_test_str = uxs::format("-- {} ... {}/{}", title, n, test_count);
        uxs::stdbuf::out().write(n_test_str).flush();

        table[std::string(it, name.end())][column_tag] = test->test();
        column_names.emplace(std::move(column_tag));

        uxs::print("{:\b>{}}", "", n_test_str.size()).flush();
        ++n;
    }

    // Print table :

    size_t most_long_name = title.size();
    for (const auto& row : table) { most_long_name = std::max(row.first.size(), most_long_name); }

    auto print_hor_line = [most_long_name, &column_names]() {
        uxs::print("+{:->{}}+", "", most_long_name + 2);
        for (const auto& col_name : column_names) {
            uxs::print("{:->{}}+", "", std::max<size_t>(col_name.empty() ? 10 : 18, col_name.size()) + 2);
        }
        uxs::stdbuf::out().endl();
    };

    print_hor_line();

    uxs::print("| {: <{}}|", title, most_long_name + 1);
    for (const auto& col_name : column_names) {
        uxs::print("{: >{}} |", col_name, std::max<size_t>(col_name.empty() ? 10 : 18, col_name.size()) + 1);
    }
    uxs::stdbuf::out().endl();

    print_hor_line();

    for (const auto& row : table) {
        uxs::print("| {: <{}}|", row.first, most_long_name + 1);
        double first_val = 0;
        for (const auto& col_name : column_names) {
            size_t col_width = std::max<size_t>(col_name.empty() ? 10 : 18, col_name.size());
            auto it = row.second.find(col_name);
            if (it != row.second.end()) {
                double val = 0.001 * it->second;
                double ratio = 100;
                if (first_val == 0) {
                    first_val = val;
                } else {
                    ratio = static_cast<int>(std::floor(.5 + (100.0 * val) / first_val));
                }
                const std::string sval = col_name.empty() ? uxs::format("{:.1f}", val) :
                                                            uxs::format("{:.1f} ({}%)", val, ratio);
                uxs::print("\033[0;{}m{: >{}}\033[0m |", ratio >= 100 ? 32 : 31, sval, col_width + 1);
            } else {
                uxs::print("{: >{}} |", '-', col_width + 1);
            }
        }
        uxs::stdbuf::out().endl();
    }

    print_hor_line();
}

int perform_test_cases(const TestSuiteSettings& settings, const TestTable& test_table) {
    for (const auto& category : test_table) {
        const auto& name = category.first;
        if (name.find("perf") != std::string_view::npos || name.find("info") != std::string_view::npos) {
            perform_tabular_test_cases(settings, name, category.second);
        } else {
            perform_common_test_cases(settings, name, category.second);
        }
    }

    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {  // NOLINT(bugprone-exception-escape)
    try {
        uxs::println("Tests version: {}", XSTR(VERSION));
        uxs::println("UXS version: {}", XSTR(VERSION_UXS));
        uxs::println("UXS-legacy version: {}", XSTR(VERSION_UXS_LEGACY));
#if !defined(NDEBUG)
        uxs::println("Debug mode!");
#endif  // !defined(NDEBUG)
#if UXS_ITERATOR_DEBUG_LEVEL != 0
        uxs::println("Iterator debugging enabled!");
#endif  // UXS_ITERATOR_DEBUG_LEVEL != 0
#if defined(UXS_DEBUG_REDUCED_BUFFERS)
        uxs::println("Using reduced buffers!");
#endif  // defined(UXS_DEBUG_REDUCED_BUFFERS)

        g_test_suite_settings = est::make_unique<TestSuiteSettings>();
        auto& settings = *g_test_suite_settings;

        bool show_help = false;
        auto cli = uxs::cli::command(argv[0])
                   << uxs::cli::overview("Testing system for UXS library")
                   << (uxs::cli::required({"-d"}) & uxs::cli::value("<test data path>", settings.testdata_path)) %
                          "Test data directory path."
                   << (uxs::cli::option({"--include-category"}) &
                       uxs::cli::values("<category>...", settings.include_test_category)) %
                          "Include test categories."
                   << (uxs::cli::option({"--exclude-category"}) &
                       uxs::cli::values("<category>...", settings.exclude_test_category)) %
                          "Exclude test categories."
                   << (uxs::cli::option({"--include-group"}) &
                       uxs::cli::values("<group>...", settings.include_test_group)) %
                          "Include test groups."
                   << (uxs::cli::option({"--exclude-group"}) &
                       uxs::cli::values("<group>...", settings.exclude_test_group)) %
                          "Exclude test groups."
                   << (uxs::cli::option({"-j", "--jobs="}) & uxs::cli::value("<N>", settings.proc_num)) %
                          "Maximum job count to use."
                   << uxs::cli::option({"-v"}).set(settings.verbose) % "Print test file names and lines for each test."
                   << uxs::cli::option({"-h", "--help"}).set(show_help) % "Display this information.";

        auto parse_result = cli->parse(argc, argv);
        if (show_help) {
            uxs::stdbuf::out().write(parse_result.node->get_command()->make_man_page(uxs::cli::text_coloring::colored));
            return 0;
        }
        if (parse_result.status != uxs::cli::parsing_status::ok) {
            switch (parse_result.status) {
                case uxs::cli::parsing_status::unknown_option: {
                    uxs::println(uxs::stdbuf::err(), "\033[0;31merror:\033[0m unknown command line option `{}`",
                                 argv[parse_result.argc_parsed]);
                } break;
                case uxs::cli::parsing_status::invalid_value: {
                    if (parse_result.argc_parsed < argc) {
                        uxs::println(uxs::stdbuf::err(), "\033[0;31merror:\033[0m invalid command line argument `{}`",
                                     argv[parse_result.argc_parsed]);
                    } else {
                        uxs::println(uxs::stdbuf::err(),
                                     "\033[0;31merror:\033[0m expected command line argument after `{}`",
                                     argv[parse_result.argc_parsed - 1]);
                    }
                } break;
                case uxs::cli::parsing_status::unspecified_option: {
                    if (settings.testdata_path.empty()) {
                        uxs::println(uxs::stdbuf::err(), "\033[0;31merror:\033[0m unspecified test data path");
                    }
                } break;
                default: break;
            }
            return -1;
        }

        settings.proc_num = std::max(1U, settings.proc_num);
        if (!settings.testdata_path.empty() && settings.testdata_path.back() != '/' &&
            settings.testdata_path.back() != '\\') {
            settings.testdata_path.push_back('/');
        }

        uxs::println("Using up to {} threads", settings.proc_num);

        const TestTable test_table = organize_test_cases(settings);

        g_random_generator = est::make_unique<RandomGenerator>();

        int ret = perform_test_cases(settings, test_table);

        if (T::instance_count != 0) {
            uxs::stdbuf::out().endl();
            uxs::println("------ \033[0;35mWARNING!\033[0m Undestroyed T objects");
            uxs::println("-- T::not_empty_count = {}", T::not_empty_count);
            uxs::println("-- T::instance_count = {}", T::instance_count);
            ret = -1;
        }

        if (dump_and_destroy_global_pool() < 0) { ret = -1; }

        return ret;

    } catch (const std::exception& ex) {
        uxs::stdbuf::out().endl();
        uxs::println("\033[0;31mexception caught: \033[0m ({})            ", ex.what());
        return -1;
    }
}

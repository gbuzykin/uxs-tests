#include "uxs_testsuite/suite.h"

#include <uxs/cli/parser.h>
#include <uxs/common.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <exception>
#include <map>
#include <numeric>
#include <vector>

using namespace uxs_testsuite;

std::int64_t TestType::not_empty_count = 0;
std::int64_t TestType::instance_count = 0;

const TestCase* TestCase::first_avail = nullptr;

std::unique_ptr<TestSystem> TestSystem::system_;

template<>
void uxs_testsuite::use_variable(std::int64_t&) noexcept {}

template<>
void uxs_testsuite::use_variable(std::size_t&) noexcept {}

std::string uxs_testsuite::report_error(const char* file, int line, const char* msg) {
    return uxs::format("{}:{}: {}", file, line, msg);
}

std::string uxs_testsuite::report_error(const char* file, int line, const char* msg, const char* tag) {
    return uxs::format("{}:{}: {} ({})", file, line, msg, tag);
}

namespace {

const std::array<std::pair<std::string_view, std::string_view>, 4> g_category_title{{
    {"", "Sanity Tests"},
    {"bruteforce", "Bruteforce Tests"},
    {"performance", "Performance Tests"},
    {"metrics", "Metrics"},
}};

std::string_view get_category_title(std::string_view name) {
    for (const auto& sub : g_category_title) {
        if ((sub.first.empty() && name.empty()) ||
            (!sub.first.empty() && name.find(sub.first) != std::string_view::npos)) {
            return sub.second;
        }
    }
    return name;
}

}  // namespace

struct TestSystem::TestGroup {
    std::vector<const TestCase*> tests;
};

struct TestSystem::TestCategory {
    unsigned result_offset;
    std::map<std::string_view, TestGroup> groups;
};

struct TestSystem::TestTable {
    std::map<std::string_view, TestCategory> categories;
};

struct TestSystem::TestResult {
    std::string_view tag;
    TestResultValue value;
};

TestSystem::TestSystem(uxs::db::value settings)
    : settings_(std::move(settings)), seed_{rd_(), rd_(), rd_(), rd_(), rd_()}, generator_(seed_) {}

TestSystem::~TestSystem() {}

int TestSystem::run_tests() {
    if (DEBUG_MODE) { uxs::println("Debug mode!"); }
#if UXS_ITERATOR_DEBUG_LEVEL != 0
    uxs::println("Iterator debugging enabled!");
#endif  // UXS_ITERATOR_DEBUG_LEVEL != 0
#if defined(UXS_DEBUG_REDUCED_BUFFERS)
    uxs::println("Using reduced buffers!");
#endif  // defined(UXS_DEBUG_REDUCED_BUFFERS)
    uxs::println("Using up to {} threads", settings_.value<unsigned>("job_count"));

    TestTable test_table;
    const unsigned test_count = organize_test_cases(test_table);
    test_results_ = std::unique_ptr<TestResult[]>(::new TestResult[test_count]);
    const unsigned failure_count = perform_test_cases(test_table);
    const int result = cleanup();
    if (result != 0) { return result; }
    return static_cast<int>(failure_count);
}

std::string TestSystem::get_data_path(std::string_view ref_path) const {
    auto data_path = settings_.value<std::string>("testdata_path");
    if (data_path.empty()) { return std::string(ref_path); }
    if (data_path.back() != '/' && data_path.back() != '\\') { data_path.push_back('/'); }
    if (ref_path.empty()) { return data_path; }
    data_path += ref_path[0] != '/' && ref_path[0] != '\\' ? ref_path : ref_path.substr(1);
    return data_path;
}

void TestSystem::set_result(TestResultValue result, std::string_view tag) noexcept {
    *current_test_result_ = TestResult{tag, std::move(result)};
    print_result_table_ = true;
}

int TestSystem::cleanup() {
    if (TestType::instance_count == 0) { return 0; }
    uxs::println("\n------ \033[0;35mWARNING!\033[0m Undestroyed TestType objects");
    uxs::println("-- TestType::not_empty_count = {}", TestType::not_empty_count);
    uxs::println("-- TestType::instance_count = {}", TestType::instance_count);
    return -1;
}

unsigned TestSystem::organize_test_cases(TestTable& test_table) {
    const auto is_matched = [](std::string_view name, const uxs::db::value& list) {
        for (const auto& sub : list) {
            if (name.find(sub.value().as_string_view()) != std::string_view::npos) { return true; }
        }
        return false;
    };

    const auto& include_category_list = settings_.value("include_category_list");
    const auto& exclude_category_list = settings_.value("exclude_category_list");
    const auto& include_group_list = settings_.value("include_group_list");
    const auto& exclude_group_list = settings_.value("exclude_group_list");

    for (const TestCase* test = TestCase::first_avail; test != nullptr; test = test->next_avail) {
        const bool is_sanity_test = test->category.empty();
        const bool include_category = is_matched(test->category, include_category_list) &&
                                      !is_matched(test->category, exclude_category_list);
        const bool include_group = (include_group_list.empty() || is_matched(test->group, include_group_list)) &&
                                   !is_matched(test->group, exclude_group_list);
        if (is_sanity_test /* run sanity tests anyway */ || (include_category && include_group)) {
            test_table.categories[test->category].groups[test->group].tests.emplace_back(test);
        }
    }

    unsigned result_offset = 0;
    for (auto& category : test_table.categories) {
        category.second.result_offset = result_offset;
        for (auto& group : category.second.groups) { result_offset += group.second.tests.size(); }
    }

    return result_offset;
}

unsigned TestSystem::perform_test_cases(const TestTable& test_table) {
    unsigned failure_count = 0;
    for (const auto& category : test_table.categories) {
        const auto title = get_category_title(category.first);
        failure_count += run_category_tests(title, category.second);
        if (print_result_table_) { print_result_table(title, category.second); }
    }
    uxs::stdbuf::out().endl();
    return failure_count;
}

unsigned TestSystem::run_category_tests(std::string_view title, const TestCategory& category) {
    uxs::println("\n----------- {} -----------", title);

    const bool verbose = settings_.value<bool>("verbose");

    unsigned total_failure_count = 0;
    unsigned n_result = 0;
    print_result_table_ = false;

    for (const auto& group : category.groups) {
        uxs::print("-- {} ... ", group.first).flush();
        const unsigned test_count = group.second.tests.size();
        unsigned n_test = 0;
        unsigned failure_count = 0;
        std::string n_test_str;
        const auto start_time = std::chrono::system_clock::now();
        for (auto& test : group.second.tests) {
            n_test_str = uxs::format("{}/{} ", n_test + 1, test_count);
            auto& result = test_results_[category.result_offset + n_result];
            result = TestResult{};
            current_test_result_ = &result;
            if (verbose) {
                uxs::print("\033[0;36m{}\033[0m {}:{} ", n_test_str, test->file_name, test->line).flush();
                try {
                    test->test_func();
                    uxs::println("\033[0;32m- OK!\033[0m");
                } catch (const std::exception& e) {
                    uxs::println("\033[0;31m- FAILED!\033[0m ({})", e.what());
                    ++failure_count;
                }
            } else {
                uxs::print("\033[0;36m{}\033[0m", n_test_str).flush();
                try {
                    test->test_func();
                    uxs::stdbuf::out().fill_n(n_test_str.size(), '\b');
                } catch (const std::exception& e) {
                    uxs::println("{}:{} \033[0;31m- FAILED!\033[0m ({})", test->file_name, test->line, e.what());
                    ++failure_count;
                }
            }
            ++n_result;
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
            uxs::print(" (finished in {}:{:02}:{:02})", h, m, s);
        }
        uxs::stdbuf::out().fill_n(n_test_str.size(), ' ').endl();
        total_failure_count += failure_count;
    }

    return total_failure_count;
}

void TestSystem::print_result_table(std::string_view title, const TestCategory& category) {
    // Collect table data :

    struct ColumnHeader {
        std::string_view title;
        unsigned width;
        explicit ColumnHeader(std::string_view title) : title(title), width(0) {}
    };

    struct Row {
        std::string_view name;
        std::vector<unsigned> cells;
        explicit Row(std::string_view name) : name(name) {}
    };

    std::vector<ColumnHeader> columns;
    std::vector<Row> table;

    table.reserve(category.groups.size());

    unsigned n_result = 1;  // Reserve #0 for N/A

    for (const auto& group : category.groups) {
        const auto& name = group.first;
        if (name.empty() || group.second.tests.empty()) { continue; }

        table.emplace_back(name);

        columns.reserve(group.second.tests.size());
        table.back().cells.reserve(group.second.tests.size());

        for (unsigned n_test = 0; n_test < group.second.tests.size(); ++n_test) {
            const auto& tag = test_results_[category.result_offset + n_result - 1].tag;

            auto column_it = std::find_if(columns.begin(), columns.end(),
                                          [tag](decltype(*columns.begin()) item) { return item.title == tag; });
            if (column_it == columns.end()) {
                columns.emplace_back(tag);
                column_it = columns.end() - 1;
            }

            const unsigned n_column = static_cast<unsigned>(column_it - columns.begin());
            if (n_column >= table.back().cells.size()) { table.back().cells.resize(n_column + 1); }
            table.back().cells[n_column] = n_result;
            ++n_result;
        }
    }

    // Sort columns :

    std::vector<unsigned> column_indices(columns.size());
    std::iota(column_indices.begin(), column_indices.end(), 0);
    std::sort(column_indices.begin(), column_indices.end(),
              [&columns](unsigned a, unsigned b) { return columns[a].title < columns[b].title; });

    // Format values :

    struct CellValue {
        std::string text;
        int ratio;
    };

    std::vector<CellValue> str_values(n_result);

    for (const auto& row : table) {
        const unsigned n_ref_result = column_indices[0] < row.cells.size() ? row.cells[column_indices[0]] : 0;
        for (unsigned n_column : column_indices) {
            const unsigned n_result = n_column < row.cells.size() ? row.cells[n_column] : 0;
            if (n_result == 0) { continue; }  // N/A
            const auto& value = test_results_[category.result_offset + n_result - 1].value;
            switch (value.type()) {
                case TestResultValue::Type::DOUBLE: {
                    const auto& ref_value = test_results_[category.result_offset + n_ref_result - 1].value;
                    if (n_ref_result != n_result && ref_value.type() == TestResultValue::Type::DOUBLE) {
                        const int percents = static_cast<int>(
                            std::floor(.5 + (100.0 * value.value<double>()) / ref_value.value<double>()));
                        str_values[n_result].text = uxs::format("{:.1f} ({}%)", value.value<double>(), percents);
                        str_values[n_result].ratio = percents - 100;
                    } else {
                        str_values[n_result].text = uxs::format("{:.1f}", value.value<double>());
                    }
                } break;
                case TestResultValue::Type::INTEGER: {
                    str_values[n_result].text = uxs::format("{}", value.value<int>());
                } break;
                case TestResultValue::Type::STRING: {
                    str_values[n_result].text = value.value<std::string>();
                } break;
                default: break;
            }
        }
    }

    // Evaluate column widths :

    unsigned name_column_width = static_cast<unsigned>(title.size());
    for (auto& column : columns) { column.width = static_cast<unsigned>(column.title.size()); }
    for (const auto& row : table) {
        name_column_width = std::max(name_column_width, static_cast<unsigned>(row.name.size()));
        for (unsigned n_column = 0; n_column < row.cells.size(); ++n_column) {
            columns[n_column].width = std::max(columns[n_column].width,
                                               static_cast<unsigned>(str_values[row.cells[n_column]].text.size()));
        }
    }

    // Print table :

    uxs::print("\n| {: <{}} |", title, name_column_width);
    for (unsigned n_column : column_indices) {
        const auto& column = columns[n_column];
        uxs::print(" {: >{}} |", column.title, column.width);
    }

    uxs::print("\n|{:-<{}}|", ':', 2 + name_column_width);
    for (unsigned n_column : column_indices) { uxs::print("{:->{}}|", ':', 2 + columns[n_column].width); }

    for (const auto& row : table) {
        uxs::print("\n| {: <{}} |", row.name, name_column_width);
        for (unsigned n_column : column_indices) {
            const auto& value = str_values[n_column < row.cells.size() ? row.cells[n_column] : 0];
            uxs::print(" \033[0;{}m{: >{}}\033[0m |", value.ratio >= 0 ? 32 : 31, value.text, columns[n_column].width);
        }
    }

    uxs::stdbuf::out().endl();
}

int TestSystem::load_settings(est::span<const char*> cli_args, uxs::db::value& settings) {
    bool show_help = false;
    bool verbose = false;
    unsigned job_count = 0;
    std::string_view testdata_path;

    auto& include_category_list = settings["include_category_list"];
    auto& exclude_category_list = settings["exclude_category_list"];
    auto& include_group_list = settings["include_group_list"];
    auto& exclude_group_list = settings["exclude_group_list"];

    const auto cli =
        uxs::cli::command(cli_args[0])
        << uxs::cli::overview("Testing system for UXS library")
        << (uxs::cli::required({"-d"}) & uxs::cli::value("<test data path>", testdata_path)) %
               "Test data directory path."
        << (uxs::cli::option({"--include-category"}) & uxs::cli::values("<category>...",
                                                                        [&include_category_list](std::string_view arg) {
                                                                            include_category_list.push_back(arg);
                                                                        })) %
               "Include test categories."
        << (uxs::cli::option({"--exclude-category"}) & uxs::cli::values("<category>...",
                                                                        [&exclude_category_list](std::string_view arg) {
                                                                            exclude_category_list.push_back(arg);
                                                                        })) %
               "Exclude test categories."
        << (uxs::cli::option({"--include-group"}) &
            uxs::cli::values("<group>...",
                             [&include_group_list](std::string_view arg) { include_group_list.push_back(arg); })) %
               "Include test groups."
        << (uxs::cli::option({"--exclude-group"}) &
            uxs::cli::values("<group>...",
                             [&exclude_group_list](std::string_view arg) { exclude_group_list.push_back(arg); })) %
               "Exclude test groups."
        << (uxs::cli::option({"-j", "--jobs="}) & uxs::cli::value("<N>", job_count)) % "Maximum job count to use."
        << uxs::cli::option({"-v", "--verbose"}).set(verbose) % "Print test file names and lines for each test."
        << uxs::cli::option({"-h", "--help"}).set(show_help) % "Display this information.";

    auto parse_result = cli->parse(cli_args.subspan(1));
    if (show_help) {
        uxs::stdbuf::out().write(parse_result.node->get_command()->make_man_page(uxs::cli::text_coloring::colored));
        return 1;
    }

    if (parse_result.status != uxs::cli::parsing_status::ok) {
        switch (parse_result.status) {
            case uxs::cli::parsing_status::unknown_option: {
                uxs::println(uxs::stdbuf::err(), "\033[0;31merror:\033[0m unknown command line option `{}`",
                             cli_args[parse_result.args_parsed]);
            } break;
            case uxs::cli::parsing_status::invalid_value: {
                if (parse_result.args_parsed < cli_args.size()) {
                    uxs::println(uxs::stdbuf::err(), "\033[0;31merror:\033[0m invalid command line argument `{}`",
                                 cli_args[parse_result.args_parsed]);
                } else {
                    uxs::println(uxs::stdbuf::err(),
                                 "\033[0;31merror:\033[0m expected command line argument after `{}`",
                                 cli_args[parse_result.args_parsed - 1]);
                }
            } break;
            case uxs::cli::parsing_status::unspecified_option: {
                if (testdata_path.empty()) {
                    uxs::println(uxs::stdbuf::err(), "\033[0;31merror:\033[0m unspecified test data path");
                }
            } break;
            default: break;
        }
        return -1;
    }

    settings["testdata_path"] = testdata_path;
    settings["job_count"] = std::max(1U, job_count);
    settings["verbose"] = verbose;

    return 0;
}

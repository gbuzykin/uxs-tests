#include "uxs_testsuite/suite.h"
#include "uxs_testsuite/util/system_tools.h"
#include "uxs_testsuite/util/thread_pool.h"

#include <uxs/byteseq.h>
#include <uxs/db/json.h>
#include <uxs/fixed_dynarray.h>
#include <uxs/io/byteseqdev.h>
#include <uxs/io/devbuf.h>
#include <uxs/io/filebuf.h>
#include <uxs/io/iostate.h>
#include <uxs/string_conv.h>

#include <functional>
#include <limits>
#include <unordered_set>

#if __cplusplus >= 201703L
#    include <uxs/db/value_serialize.h>
#endif

namespace {

//-----------------------------------------------------------------------------
// Sanity tests

ADD_TEST_CASE_2("", "json reader and writer") {
    const auto file_name = uxs_testsuite::TestSystem::instance().get_data_path("json/pass4.json");

    uxs::filebuf ifile(file_name.c_str(), "r");
    VERIFY(ifile);

    const std::size_t sz = static_cast<std::size_t>(ifile.seek(0, uxs::seekdir::end));
    ifile.seek(0);

    std::string txt;
    txt.resize(sz);
    txt.resize(ifile.read(est::as_span(&txt[0], sz)));

    uxs::db::value root = uxs::db::json::parse(txt);
    VERIFY(!root.is_null());
    VERIFY(root["array_of_strings"][0].as_string() == "1");
    VERIFY(root["array_of_strings"][1].as_string() == "2");
    VERIFY(root["array_of_strings"][2].as_string() == "3");
    VERIFY(root["object"]["array_of_i32"][0].as_int() == 1);
    VERIFY(root["object"]["array_of_i32"][1].as_int() == 2);
    VERIFY(root["object"]["array_of_i32"][2].as_int() == 3);
    VERIFY(root["object"]["d_val"].as_double() == 12.5646);
    VERIFY(root["object"]["i32_val"].as_int() == 123456);
    VERIFY(root["object"]["mixed_array"][0].as_int() == 1);
    VERIFY(root["object"]["mixed_array"][1]["T"].as_bool() == true);
    VERIFY(root["object"]["mixed_array"][1]["F"].as_bool() == false);
    VERIFY(root["object"]["mixed_array"][2].as_string() == "3");
    VERIFY(root["object"]["str_val"].as_string() == "hello");
    VERIFY(root["object"]["bool_val"].as_bool() == true);
    VERIFY(root["null"].is_null());

    VERIFY(uxs::format("{:.2p}", root) == txt);
}

ADD_TEST_CASE_2("", "json reader and writer") {
    const auto path_name = uxs_testsuite::TestSystem::instance().get_data_path("json/");
    const auto file_names = util::enum_files_in_directory(path_name, ".json");

    for (const auto& file_name : file_names) {
        uxs::db::value root;

        const bool is_valid = file_name.find("invalid") == std::string::npos &&
                              file_name.find("fail") == std::string::npos;

        try {
            {  // parse
                uxs::filebuf ifile(file_name.c_str(), "r");
                VERIFY(ifile);
                root = uxs::db::json::parse(ifile);
            }

            VERIFY(is_valid);

            bool skip_round_trip = false;

            {  // check expected
                std::string expected_file_name = file_name;
                const auto pos = expected_file_name.rfind('.');
                if (pos != std::string::npos) { expected_file_name.resize(pos); }
                expected_file_name += ".expected";

                uxs::filebuf ifile(expected_file_name.c_str(), "r");
                do {
                    bool nl = true;
                    auto ch = ifile.get();
                    while (ifile && (ch != '.' || !nl)) {
                        nl = ch == '\n';
                        ch = ifile.get();
                    }
                    if (!ifile) { break; }
                    std::string sval;
                    uxs::db::value* v = &root;
                    bool eol = false;
                    do {
                        switch (ch) {
                            case '[': {
                                std::size_t i = 0;
                                ch = ifile.get();
                                while (ifile && uxs::is_digit{}(ch)) {
                                    i = 10U * i + ch - '0';
                                    ch = ifile.get();
                                }
                                VERIFY(ch == ']');
                                v = &(*v)[i];
                                ch = ifile.get();
                            } break;
                            case '.': {
                                std::string name;
                                ch = ifile.get();
                                while (ifile && ch != '.' && ch != '[' && ch != '=' && ch != '\n') {
                                    name += static_cast<char>(ch);
                                    ch = ifile.get();
                                }
                                if (!name.empty()) {
                                    if (name == "$") { name = ""; }  // empty name marker
                                    v = &(*v)[name];
                                }
                            } break;
                            case '=': {
                                ch = ifile.get();
                                while (ifile && ch != '\n') {
                                    sval += static_cast<char>(ch);
                                    ch = ifile.get();
                                }
                                eol = true;
                            } break;
                            default: VERIFY(false); break;
                        }
                    } while (ifile && !eol);

                    VERIFY(!sval.empty());

                    if (sval == "null") {
                        VERIFY(v->is_null());
                    } else if (sval == "false") {
                        VERIFY(v->is_bool() && v->as_bool() == false);
                    } else if (sval == "true") {
                        VERIFY(v->is_bool() && v->as_bool() == true);
                    } else if (sval == "[]") {
                        VERIFY(v->is_array());
                    } else if (sval == "{}") {
                        VERIFY(v->is_object());
                    } else if (sval[0] == '\"' && sval.size() >= 2) {
                        VERIFY(v->is_string() && v->as_string_view() == sval.substr(1, sval.size() - 2));
                    } else if (sval.find_first_of(".eEin") != std::string::npos) {  // verify as double
                        VERIFY(v->is_double() && v->as_double() == uxs::from_string<double>(sval));
                        // json format does not support `inf` and `nan`
                        skip_round_trip = sval.find_first_of("in") != std::string::npos;
                    } else {
                        uxs::sconv_errc ec = uxs::sconv_errc::invalid;
                        if (sval[0] == '-') {
                            const std::int32_t i32 = uxs::from_string_errc<std::int32_t>(sval, ec);
                            if (ec == uxs::sconv_errc::ok) {  // verify as signed 32-bit
                                VERIFY(v->is_int() && v->as_int() == i32);
                            } else {  // verify as signed 64-bit
                                const std::int64_t i64 = uxs::from_string_errc<std::int64_t>(sval, ec);
                                if (ec == uxs::sconv_errc::ok) {
                                    VERIFY(v->is_int64() && v->as_int64() == i64);
                                } else {  // verify as double
                                    VERIFY(v->is_double() && v->as_double() == uxs::from_string<double>(sval));
                                }
                            }
                        } else {
                            const std::uint32_t u32 = uxs::from_string_errc<std::uint32_t>(sval, ec);
                            if (ec == uxs::sconv_errc::ok) {  // verify as unsigned 32-bit
                                VERIFY(v->is_uint() && v->as_uint() == u32);
                            } else {  // verify as unsigned 64-bit
                                const std::uint64_t u64 = uxs::from_string_errc<std::uint64_t>(sval, ec);
                                if (ec == uxs::sconv_errc::ok) {
                                    VERIFY(v->is_uint64() && v->as_uint64() == u64);
                                } else {  // verify as double
                                    VERIFY(v->is_double() && v->as_double() == uxs::from_string<double>(sval));
                                }
                            }
                        }
                    }
                } while (ifile);
            }

            VERIFY(skip_round_trip || root == uxs::db::json::parse(uxs::format("{:c}", root)));

        } catch (const uxs::db::json::json_error& ex) {
            if (is_valid) { throw std::runtime_error(uxs::format("{}:{}", file_name, ex.what())); }
        }
    }
}

#if __cplusplus >= 201703L
ADD_TEST_CASE_2("", "json reader and writer") {
    const auto path_name = uxs_testsuite::TestSystem::instance().get_data_path("json/pass4.json");

    uxs::filebuf ifile(path_name.c_str(), "r");
    VERIFY(ifile);

    const auto v_ref = uxs::db::json::parse(ifile);

    uxs::byteseq seq;

    {
        uxs::byteseqdev dev(seq);
        uxs::bdevbuf os(dev, uxs::iomode::out);

        os << v_ref;
    }

    uxs::db::value v;

    {
        uxs::byteseqdev dev(seq);
        uxs::bdevbuf is(dev, uxs::iomode::in);

        is >> v;
    }

    VERIFY(v == v_ref);
}
#endif

//-----------------------------------------------------------------------------
// Bruteforce tests

constexpr std::uint64_t BRUTEFORCE_N = !DEBUG_MODE ? 4000000 : 10000;

uxs::db::value gen_random_database(std::default_random_engine& generator, int level = 0) {
    auto get_string = [&generator](std::size_t max_len) {
        const std::size_t sz = std::uniform_int_distribution<std::size_t>{0, max_len}(generator);
        std::string s;
        s.reserve(sz);
        for (std::size_t n = 0; n != sz; ++n) {
            const bool is_special = std::uniform_int_distribution<int>{0, 99}(generator) == 0;
            s += is_special ? static_cast<char>(std::uniform_int_distribution<int>{1, 32}(generator)) :
                              static_cast<char>(std::uniform_int_distribution<int>{32, 126}(generator));
        }
        return s;
    };

    const int case_min = level == 0 ? 8 : 0;
    const int case_max = level < 10 ? 9 : 7;

    switch (std::uniform_int_distribution<int>{case_min, case_max}(generator)) {
        case 0: return {};
        case 1: return std::uniform_int_distribution<int>{0, 1}(generator) == 1;
        case 2: {
            return std::uniform_int_distribution<std::int32_t>{std::numeric_limits<std::int32_t>::min(),
                                                               std::numeric_limits<std::int32_t>::max()}(generator);
        } break;
        case 3: {
            return std::uniform_int_distribution<std::uint32_t>{
                static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max()) + 1,
                std::numeric_limits<std::uint32_t>::max()}(generator);
        } break;
        case 4: {
            if (std::uniform_int_distribution<int>{0, 1}(generator) == 1) {
                return std::uniform_int_distribution<std::int64_t>{
                    static_cast<std::int64_t>(std::numeric_limits<std::int32_t>::max()) + 1,
                    std::numeric_limits<std::int64_t>::max()}(generator);
            }
            return std::uniform_int_distribution<std::int64_t>{
                std::numeric_limits<std::int64_t>::min(),
                static_cast<std::int64_t>(std::numeric_limits<std::int32_t>::min()) - 1,
            }(generator);

        } break;
        case 5: {
            return std::uniform_int_distribution<std::uint64_t>{
                static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) + 1,
                std::numeric_limits<std::uint64_t>::max()}(generator);
        } break;
        case 6: return std::uniform_real_distribution<double>{-1.e+100, 1.e+100}(generator);
        case 7: return uxs::db::value{get_string(50)};
        case 8: {
            const std::size_t sz = std::uniform_int_distribution<std::size_t>{0, 20}(generator);
            uxs::db::value v;
            v.reserve(uxs::db::array_tag, sz);
            for (std::size_t n = 0; n != sz; ++n) { v.push_back(gen_random_database(generator, level + 1)); }
            if (sz == 0) { v = uxs::db::value(uxs::db::array_tag); }
            return v;
        } break;
        case 9: {
            const std::size_t sz = std::uniform_int_distribution<std::size_t>{0, 20}(generator);
            uxs::db::value v;
            for (std::size_t n = 0; n != sz; ++n) {
                v.append_new(get_string(20), gen_random_database(generator, level + 1));
            }
            if (sz == 0) { v = uxs::db::value(uxs::db::object_tag); }
            return v;
        } break;
        default: return {};
    }
}

struct test_context {
    explicit test_context(std::seed_seq& seed) : generator(seed) {}
    std::default_random_engine generator;
};

ADD_TEST_CASE_2("1-bruteforce", "json reader and writer") {
    const std::uint64_t iter_count = BRUTEFORCE_N;
    auto& system = uxs_testsuite::TestSystem::instance();
    auto& rd = system.get_random_device();
    const unsigned job_count = system.get_settings().value<unsigned>("job_count");

    const auto test_func = [](test_context& ctx) {
        const auto v = gen_random_database(ctx.generator);
        const auto s = uxs::to_string(v);
        return uxs::db::json::parse(s) == v;
    };

    uxs::fixed_dynarray<test_context, 0> ctx(uxs::capacity_t{job_count});
    for (unsigned n_job = 0; n_job < job_count; ++n_job) {
        std::seed_seq seed{rd(), rd(), rd(), rd(), rd()};
        ctx.emplace_back(seed);
    }

    using work_item_t = decltype(util::make_work_item(test_func, std::ref(ctx[0])));
    uxs::fixed_dynarray<work_item_t, 0> work_items(uxs::capacity_t{job_count});

    util::thread_pool thread_pool("", job_count);
    thread_pool.set_semaphore(job_count);

    int progress = -1;
    for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
        uxs_testsuite::print_progress(iter, iter_count, progress);

        unsigned n_job = static_cast<unsigned>(work_items.size());

        if (n_job == job_count) {
            thread_pool.acquire_semaphore(n_job - 1);
            for (n_job = 0; n_job < job_count; ++n_job) {
                const auto result = work_items[n_job].get_future().try_get();
                if (!result) { continue; }
                if (*result) { break; }
                thread_pool.acquire_semaphore(0);
                VERIFY(false);
            }
        } else {
            work_items.emplace_back(test_func, std::ref(ctx[n_job]));
        }

        thread_pool.queue(work_items[n_job]);
    }

    thread_pool.acquire_semaphore(0);
    for (auto& item : work_items) { VERIFY(item.get_future().get()); }
}

struct test_context_file {
    test_context_file(std::string file_name, std::seed_seq& seed) : file_name(std::move(file_name)), generator(seed) {}
    std::string file_name;
    std::default_random_engine generator;
};

ADD_TEST_CASE_2("1-bruteforce", "json reader and writer (file)") {
    const std::uint64_t iter_count = BRUTEFORCE_N;
    auto& system = uxs_testsuite::TestSystem::instance();
    auto& rd = system.get_random_device();
    const unsigned job_count = system.get_settings().value<unsigned>("job_count");

    const auto test_func = [](test_context_file& ctx) {
        const auto v = gen_random_database(ctx.generator);

        {
            uxs::filebuf ofile(ctx.file_name.c_str(), "w");
            VERIFY(ofile);
            uxs::print(ofile, "{:.2tP}", v);
        }

        uxs::filebuf ifile(ctx.file_name.c_str(), "r");
        return uxs::db::json::parse(ifile) == v;
    };

    uxs::fixed_dynarray<test_context_file, 0> ctx(uxs::capacity_t{job_count});
    for (unsigned n_job = 0; n_job < job_count; ++n_job) {
        std::seed_seq seed{rd(), rd(), rd(), rd(), rd()};
        ctx.emplace_back(system.get_data_path(uxs::format("json/test-file-{}.json", n_job)), seed);
    }

    using work_item_t = decltype(util::make_work_item(test_func, std::ref(ctx[0])));
    uxs::fixed_dynarray<work_item_t, 0> work_items(uxs::capacity_t{job_count});

    util::thread_pool thread_pool("", job_count);
    thread_pool.set_semaphore(job_count);

    int progress = -1;
    for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
        uxs_testsuite::print_progress(iter, iter_count, progress);

        unsigned n_job = static_cast<unsigned>(work_items.size());

        if (n_job == job_count) {
            thread_pool.acquire_semaphore(n_job - 1);
            for (n_job = 0; n_job < job_count; ++n_job) {
                const auto result = work_items[n_job].get_future().try_get();
                if (!result) { continue; }
                if (*result) { break; }
                thread_pool.acquire_semaphore(0);
                VERIFY(false);
            }
        } else {
            work_items.emplace_back(test_func, std::ref(ctx[n_job]));
        }

        thread_pool.queue(work_items[n_job]);
    }

    thread_pool.acquire_semaphore(0);
    for (auto& item : work_items) { VERIFY(item.get_future().get()); }
    for (const auto& item : ctx) { util::remove_file(item.file_name.c_str()); }
}

ADD_TEST_CASE_2("1-bruteforce", "json reader and writer (hash)") {
    const std::uint64_t iter_count = BRUTEFORCE_N / 50;
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();

    int progress = -1;
    for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
        uxs_testsuite::print_progress(iter, iter_count, progress);

        uxs::db::value v;
        std::unordered_set<int> s;

        auto check = [&v, &s, &generator]() {
            for (int i = 0; i < 100000; ++i) {
                const int n = std::uniform_int_distribution<int>{0, 300000}(generator);
                auto it = v.find(uxs::to_string(n));
                if (it != v.end()) {
                    VERIFY(s.find(n) != s.end());
                    VERIFY((*it).value().value<int>() == n);
                } else {
                    VERIFY(s.find(n) == s.end());
                }
            }
        };

        for (int i = 0; i < 30000; ++i) {
            const int n = std::uniform_int_distribution<int>{0, 300000}(generator);
            v.append_new(uxs::to_string(n), n);
            s.emplace(n);
        }

        check();

        for (int i = 0; i < 10000; ++i) {
            const int n = std::uniform_int_distribution<int>{0, 300000}(generator);
            v.erase(uxs::to_string(n));
            s.erase(n);
        }

        check();
    }
}

#if __cplusplus >= 201703L
ADD_TEST_CASE_2("1-bruteforce", "json reader and writer (serialize)") {
    const std::uint64_t iter_count = BRUTEFORCE_N;
    auto& system = uxs_testsuite::TestSystem::instance();
    auto& rd = system.get_random_device();
    const unsigned job_count = system.get_settings().value<unsigned>("job_count");

    const auto test_func = [](test_context& ctx) {
        const auto v_ref = gen_random_database(ctx.generator);

        uxs::byteseq seq;

        {
            uxs::byteseqdev dev(seq);
            uxs::bdevbuf os(dev, uxs::iomode::out);

            os << v_ref;
        }

        uxs::db::value v;

        {
            uxs::byteseqdev dev(seq);
            uxs::bdevbuf is(dev, uxs::iomode::in);

            is >> v;
        }

        return v == v_ref;
    };

    uxs::fixed_dynarray<test_context, 0> ctx(uxs::capacity_t{job_count});
    for (unsigned n_job = 0; n_job < job_count; ++n_job) {
        std::seed_seq seed{rd(), rd(), rd(), rd(), rd()};
        ctx.emplace_back(seed);
    }

    using work_item_t = decltype(util::make_work_item(test_func, std::ref(ctx[0])));
    uxs::fixed_dynarray<work_item_t, 0> work_items(uxs::capacity_t{job_count});

    util::thread_pool thread_pool("", job_count);
    thread_pool.set_semaphore(job_count);

    int progress = -1;
    for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
        uxs_testsuite::print_progress(iter, iter_count, progress);

        unsigned n_job = static_cast<unsigned>(work_items.size());

        if (n_job == job_count) {
            thread_pool.acquire_semaphore(n_job - 1);
            for (n_job = 0; n_job < job_count; ++n_job) {
                const auto result = work_items[n_job].get_future().try_get();
                if (!result) { continue; }
                if (*result) { break; }
                thread_pool.acquire_semaphore(0);
                VERIFY(false);
            }
        } else {
            work_items.emplace_back(test_func, std::ref(ctx[n_job]));
        }

        thread_pool.queue(work_items[n_job]);
    }

    thread_pool.acquire_semaphore(0);
    for (auto& item : work_items) { VERIFY(item.get_future().get()); }
}
#endif

}  // namespace

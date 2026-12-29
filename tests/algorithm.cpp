#include "uxs_testsuite/suite.h"

#include <uxs/algorithm.h>
#include <uxs/iterator.h>

#include <algorithm>
#include <array>
#include <iterator>
#include <list>
#include <map>
#include <set>
#include <tuple>
#include <vector>

STATIC_VERIFY(est::is_boolean<bool>::value);
STATIC_VERIFY(!est::is_boolean<int>::value);
STATIC_VERIFY(est::is_character<char>::value);
STATIC_VERIFY(est::is_character<wchar_t>::value);
STATIC_VERIFY(est::is_character<char16_t>::value);
STATIC_VERIFY(est::is_character<char32_t>::value);
STATIC_VERIFY(!est::is_character<int>::value);
STATIC_VERIFY(est::is_defined<est::array_element<std::string>>::value);
STATIC_VERIFY(!est::is_defined<est::array_element<int>>::value);

STATIC_VERIFY(std::conjunction<>::value);
STATIC_VERIFY(!std::conjunction<std::false_type>::value);
STATIC_VERIFY(std::conjunction<std::true_type>::value);
STATIC_VERIFY(!std::conjunction<std::false_type, std::false_type>::value);
STATIC_VERIFY(!std::conjunction<std::true_type, std::false_type>::value);
STATIC_VERIFY(!std::conjunction<std::false_type, std::true_type>::value);
STATIC_VERIFY(std::conjunction<std::true_type, std::true_type>::value);

STATIC_VERIFY(!std::disjunction<>::value);
STATIC_VERIFY(!std::disjunction<std::false_type>::value);
STATIC_VERIFY(std::disjunction<std::true_type>::value);
STATIC_VERIFY(!std::disjunction<std::false_type, std::false_type>::value);
STATIC_VERIFY(std::disjunction<std::true_type, std::false_type>::value);
STATIC_VERIFY(std::disjunction<std::false_type, std::true_type>::value);
STATIC_VERIFY(std::disjunction<std::true_type, std::true_type>::value);

STATIC_VERIFY(std::negation<std::false_type>::value);
STATIC_VERIFY(!std::negation<std::true_type>::value);

STATIC_VERIFY(est::minimum<std::integral_constant<int, 3>>::value == 3);
STATIC_VERIFY(est::minimum<std::integral_constant<int, 3>, std::integral_constant<int, 2>>::value == 2);
STATIC_VERIFY(est::minimum<std::integral_constant<int, 3>, std::integral_constant<int, 4>,
                           std::integral_constant<int, 1>>::value == 1);

STATIC_VERIFY(est::maximum<std::integral_constant<int, 3>>::value == 3);
STATIC_VERIFY(est::maximum<std::integral_constant<int, 3>, std::integral_constant<int, 2>>::value == 3);
STATIC_VERIFY(est::maximum<std::integral_constant<int, 3>, std::integral_constant<int, 4>,
                           std::integral_constant<int, 1>>::value == 4);

STATIC_VERIFY(
    est::sum<std::integral_constant<int, 3>, std::integral_constant<int, 4>, std::integral_constant<int, 1>>::value ==
    8);

STATIC_VERIFY(std::is_same<est::type_pack_element<0, int, float, void*>::type, int>::value);
STATIC_VERIFY(std::is_same<est::type_pack_element<1, int, float, void*>::type, float>::value);
STATIC_VERIFY(std::is_same<est::type_pack_element<2, int, float, void*>::type, void*>::value);

namespace {

//-----------------------------------------------------------------------------
// Sanity tests

ADD_TEST_CASE_2("", "algorithm") {
    std::vector<std::string> v{"a", "b", "c", "d", "e"};
    VERIFY(uxs::find(v, "d") == std::make_pair(std::find(v.begin(), v.end(), "d"), true));
    VERIFY(uxs::find(v, "f") == std::make_pair(v.end(), false));
    VERIFY(uxs::contains(v, "d"));
    VERIFY(!uxs::contains(v, "f"));
    VERIFY(uxs::find_if(v, [](const std::string& s) { return s >= "d"; }) ==
           std::make_pair(std::find(v.begin(), v.end(), "d"), true));
    VERIFY(uxs::find_if(v, [](const std::string& s) { return s >= "f"; }) == std::make_pair(v.end(), false));

    std::map<std::string, int> m{{"a", 1}, {"b", 2}, {"c", 3}, {"d", 4}, {"e", 5}};
    using value_type = std::decay_t<decltype(m)>::value_type;
    VERIFY(uxs::find(m, "d") == std::make_pair(m.find("d"), true));
    VERIFY(uxs::find(m, value_type{"d", 4}) == std::make_pair(m.find("d"), true));
    VERIFY(uxs::find(m, value_type{"d", 5}) == std::make_pair(m.end(), false));
    VERIFY(uxs::find(m, "f") == std::make_pair(m.end(), false));
    VERIFY(uxs::contains(m, "d"));
    VERIFY(uxs::contains(m, value_type{"d", 4}));
    VERIFY(!uxs::contains(m, value_type{"d", 5}));
    VERIFY(!uxs::contains(m, "f"));
}

ADD_TEST_CASE_2("", "algorithm") {
    std::vector<std::string> v{"a", "b", "b", "b", "c", "c", "c", "c", "d", "e"};
    VERIFY(uxs::erase(v, "b") == 3 && v.size() == 7);
    VERIFY(uxs::erase_if(v, [](const std::string& s) { return s == "c"; }) == 4 && v.size() == 3);

    std::list<std::string> l{"a", "b", "b", "b", "c", "c", "c", "c", "d", "e"};
    VERIFY(uxs::erase(l, "b") == 3 && l.size() == 7);
    VERIFY(uxs::erase_if(l, [](const std::string& s) { return s == "c"; }) == 4 && l.size() == 3);

    std::map<std::string, int> m{{"a", 1}, {"b", 2}, {"c", 3}, {"d", 4}, {"e", 5}};
    using value_type = std::decay_t<decltype(m)>::value_type;
    VERIFY(uxs::erase(m, value_type{"b", 2}) == 1 && m.size() == 4);
    VERIFY(uxs::erase(m, value_type{"c", 4}) == 0 && m.size() == 4);
    VERIFY(uxs::erase_if(m, [](const value_type& i) { return i.first == "c"; }) == 1 && m.size() == 3);

    std::multiset<std::string> ms{"a", "b", "b", "b", "c", "c", "c", "c", "d", "e"};
    VERIFY(uxs::erase_range(ms, est::make_range(ms.equal_range("b"))) == 3 && ms.size() == 7);

    std::set<std::string> s;
    // uxs::erase(s, "a");
    uxs::erase_range(s, s);

    std::vector<std::string> v1;
    uxs::erase_range(v1, v1);
    uxs::erase(v1, "aa");
}

ADD_TEST_CASE_2("", "algorithm") {
    std::vector<std::string> v{"a", "b", "b", "b", "c", "c", "c", "c", "d", "e"};
    uxs::erase_duplicates(v);
    VERIFY(v == decltype(v){"a", "b", "c", "d", "e"});

    std::list<std::string> l{"a", "b", "b", "b", "c", "c", "c", "c", "d", "e"};
    uxs::erase_duplicates(l);
    VERIFY(l == decltype(l){"a", "b", "c", "d", "e"});
}

ADD_TEST_CASE_2("", "algorithm") {
    std::vector<std::string> v{"a", "b", "c", "d", "e"};
    uxs::emplace_at(v, 3, "f");
    VERIFY(v == decltype(v){"a", "b", "c", "f", "d", "e"});
    uxs::erase_at(v, 2);
    VERIFY(v == decltype(v){"a", "b", "f", "d", "e"});
}

struct key {
    template<typename Ty>
    auto operator()(Ty&& item) const -> decltype(std::get<0>(item)) {
        return std::get<0>(item);
    }
};

struct is_equal_to {
    const char* s;
    template<typename Ty>
    bool operator()(const Ty& item) const {
        return std::get<0>(item) == s;
    }
};

ADD_TEST_CASE_2("", "algorithm") {
    std::vector<std::pair<std::string, int>> v{{"a", 0}, {"b", 1}, {"b", 2}, {"b", 3}, {"c", 4},
                                               {"c", 5}, {"c", 6}, {"c", 7}, {"d", 8}, {"e", 9}};

    VERIFY(uxs::lower_bound(v, "b", key{}) == uxs::find_if(v, is_equal_to{"b"}).first);
    VERIFY(uxs::upper_bound(v, "b", key{}) == uxs::find_if(v, is_equal_to{"c"}).first);
    VERIFY(uxs::equal_range(v, "b", key{}) ==
           std::make_pair(uxs::find_if(v, is_equal_to{"b"}).first, uxs::find_if(v, is_equal_to{"c"}).first));

    VERIFY(uxs::lower_bound(v, "cc", key{}) == uxs::find_if(v, is_equal_to{"d"}).first);
    VERIFY(uxs::upper_bound(v, "cc", key{}) == uxs::find_if(v, is_equal_to{"d"}).first);
    VERIFY(uxs::equal_range(v, "cc", key{}) ==
           std::make_pair(uxs::find_if(v, is_equal_to{"d"}).first, uxs::find_if(v, is_equal_to{"d"}).first));

    VERIFY(uxs::binary_find(v, "c", key{}) == uxs::find_if(v, is_equal_to{"c"}));
    VERIFY(uxs::binary_find(v, "cc", key{}) == std::make_pair(uxs::find_if(v, is_equal_to{"d"}).first, false));

    VERIFY(uxs::binary_contains(v, "c", key{}));
    VERIFY(!uxs::binary_contains(v, "cc", key{}));
}

ADD_TEST_CASE_2("", "algorithm") {
    std::vector<std::pair<std::string, int>> v{{"a", 1}, {"b", 2}, {"c", 3}, {"d", 4}, {"e", 5}};
    using value_type = std::decay_t<decltype(v)>::value_type;

    auto result = uxs::binary_insert_unique(v, std::make_pair("cc", 30), key{});
    VERIFY(result.second && v.size() == 6 && *result.first == value_type{"cc", 30} &&
           *std::next(result.first) == value_type{"d", 4});

    result = uxs::binary_insert_unique(v, std::make_pair("c", 35), key{});
    VERIFY(!result.second && v.size() == 6 && *result.first == value_type{"c", 3} &&
           *std::next(result.first) == value_type{"cc", 30});

    uxs::binary_access_unique(v, "bb", key{}).second = 40;
    result = uxs::binary_find(v, "bb", key{});
    VERIFY(result.second && v.size() == 7 && *result.first == value_type{"bb", 40} &&
           *std::next(result.first) == value_type{"c", 3});

    uxs::binary_access_unique(v, "bb", key{}).second = 41;
    result = uxs::binary_find(v, "bb", key{});
    VERIFY(result.second && v.size() == 7 && *result.first == value_type{"bb", 41} &&
           *std::next(result.first) == value_type{"c", 3});

    auto it = uxs::binary_insert_new(v, std::make_pair("cc", 35), key{});
    VERIFY(v.size() == 8 && *it == value_type{"cc", 35} && *std::next(it) == value_type{"cc", 30});

    uxs::binary_access_new(v, "bb", key{}).second = 45;
    result = uxs::binary_find(v, "bb", key{});
    VERIFY(result.second && v.size() == 9 && *result.first == value_type{"bb", 45} &&
           *std::next(result.first) == value_type{"bb", 41});

    VERIFY(*uxs::binary_erase_one(v, "cc", key{}) == value_type{"cc", 30});
    VERIFY(v.size() == 8);

    VERIFY(uxs::erase_range(v, est::make_range(uxs::equal_range(v, "bb", key{}))) == 2);
    VERIFY(v.size() == 6);

    VERIFY(*uxs::binary_erase_one(v, "bb", key{}) == value_type{"c", 3});
    VERIFY(v.size() == 6);

    std::vector<std::tuple<std::string, int, double>> v1;
    std::vector<std::tuple<std::string, int, double>> v2;
    for (const auto& item : v1) { uxs::binary_insert_new(v2, item, key{}); }
}

ADD_TEST_CASE_2("", "algorithm") {
    std::vector<int> v1{2, 5, 8, 22, 9, 5};
    std::vector<double> v2{4., 8.5, 9.5, 2., 7., 2.5};

    {
        std::size_t c = 0;
        int s1 = 0;
        auto result = uxs::loop_for(v1, [&](const int& v1) {
            s1 += v1;
            ++c;
        });
        VERIFY(result == v1.end());
        VERIFY(c == 6 && s1 == 51);
    }

    {
        std::size_t c = 0;
        int s1 = 0;
        double s2 = 0;
        auto result = uxs::loop_for(
            v1,
            [&](const int& v1, const double& v2) {
                s1 += v1;
                s2 += v2;
                ++c;
            },
            v2.begin());
        VERIFY(result == v1.end());
        VERIFY(c == 6 && s1 == 51 && s2 == 33.5);
    }

    {
        std::size_t c = 0;
        int s1 = 0;
        double s2 = 0;
        auto result = uxs::loop_for(
            v1,
            [&](const int& v1, const double& v2) {
                s1 += v1;
                s2 += v2;
                ++c;
                return v1 != 22;
            },
            v2.begin());
        VERIFY(result == v1.begin() + 3);
        VERIFY(c == 4 && s1 == 37 && s2 == 24.);
    }
}

//-----------------------------------------------------------------------------
// Bruteforce tests

constexpr std::uint64_t BRUTEFORCE_N = !DEBUG_MODE ? 1000000 : 100000;

ADD_TEST_CASE_2("1-bruteforce", "algorithm") {
    const std::uint64_t iter_count = BRUTEFORCE_N;
    auto& generator = uxs_testsuite::TestSystem::instance().get_random_generator();
    std::uniform_int_distribution<int> d(0, 100000);

    std::array<int, 500> a;

    int progress = -1;
    for (std::uint64_t iter = 0; iter < iter_count; ++iter) {
        uxs_testsuite::print_progress(iter, iter_count, progress);

        for (std::size_t i = 0; i < a.size(); ++i) { a[i] = d(generator); }
        std::sort(a.begin(), a.end());

        const int k = d(generator);
        const auto lower = uxs::lower_bound(a, k);  // NOLINT(readability-qualified-auto)
        const auto upper = uxs::upper_bound(a, k);  // NOLINT(readability-qualified-auto)
        VERIFY(std::lower_bound(a.begin(), a.end(), k) == lower);
        VERIFY(std::upper_bound(a.begin(), a.end(), k) == upper);
        VERIFY(uxs::equal_range(a, k) == std::make_pair(lower, upper));
    }
}

}  // namespace

#include "uxs_testsuite/db_value_tests.h"

#include <initializer_list>
#include <list>
#include <vector>

using namespace uxs_testsuite;

namespace {

int test_range_empty_to_empty() {
    uxs::db::value v(uxs::db::array_tag);
    v.assign(uxs::db::array_tag, 0, "10");
    VERIFY(v.as_array().data() == nullptr);
    CHECK_ARRAY_EMPTY(v);
    return 0;
}

int test_range_not_empty_to_empty() {
    std::initializer_list<uxs::db::value> tst = {"10", "10", "10", "10", "10"};
    uxs::db::value v(uxs::db::array_tag);
    v.assign(uxs::db::array_tag, 5, "10");
    CHECK_ARRAY(v, tst.size(), tst.begin());
    return 0;
}

int test_range_more_no_realloc() {
    std::initializer_list<uxs::db::value> init = {"1", "2", "3", "4", "5"};
    std::initializer_list<uxs::db::value> tst = {"10", "10", "10", "10", "10", "10", "10"};
    uxs::db::value v(init);
    v.reserve(uxs::db::array_tag, 10);
    auto r = v.as_array();
    v.assign(uxs::db::array_tag, 7, "10");
    VERIFY(r.data() == v.as_array().data());
    CHECK_ARRAY(v, tst.size(), tst.begin());
    return 0;
}

int test_range_more_needs_realloc() {
    std::initializer_list<uxs::db::value> init = {"1", "2", "3", "4", "5", "6", "7", "8"};
    std::initializer_list<uxs::db::value> tst = {"10", "10", "10", "10", "10", "10", "10", "10", "10", "10", "10"};
    uxs::db::value v(init);
    auto r = v.as_array();
    v.assign(uxs::db::array_tag, 11, "10");
    VERIFY(r.data() != v.as_array().data());
    CHECK_ARRAY(v, tst.size(), tst.begin());
    return 0;
}

int test_range_less() {
    std::initializer_list<uxs::db::value> init = {"1", "2", "3", "4", "5", "6", "7"};
    std::initializer_list<uxs::db::value> tst = {"10", "10", "10", "10", "10"};
    uxs::db::value v(init);
    auto r = v.as_array();
    v.assign(uxs::db::array_tag, 5, "10");
    VERIFY(r.data() == v.as_array().data());
    CHECK_ARRAY(v, tst.size(), tst.begin());
    return 0;
}

int test_range_same_amount() {
    std::initializer_list<uxs::db::value> init = {"1", "2", "3", "4", "5"};
    std::initializer_list<uxs::db::value> tst = {"10", "10", "10", "10", "10"};
    uxs::db::value v(init);
    auto r = v.as_array();
    v.assign(uxs::db::array_tag, 5, "10");
    VERIFY(r.data() == v.as_array().data());
    CHECK_ARRAY(v, tst.size(), tst.begin());
    return 0;
}

int test_range_empty_to_not_empty() {
    std::initializer_list<uxs::db::value> init = {1, 2, 3, 4, 5};
    uxs::db::value v(init);
    auto r = v.as_array();
    v.assign(uxs::db::array_tag, 0, "10");
    VERIFY(r.data() == v.as_array().data());
    CHECK_ARRAY_EMPTY(v);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "db::value", test_range_empty_to_empty);
ADD_TEST_CASE("", "db::value", test_range_not_empty_to_empty);
ADD_TEST_CASE("", "db::value", test_range_more_no_realloc);
ADD_TEST_CASE("", "db::value", test_range_more_needs_realloc);
ADD_TEST_CASE("", "db::value", test_range_less);
ADD_TEST_CASE("", "db::value", test_range_same_amount);
ADD_TEST_CASE("", "db::value", test_range_empty_to_not_empty);

#include "uxs_testsuite/db_value_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

int test_not_an_array() {
    uxs::db::value v("1");
    MUST_THROW(v.append(uxs::db::array_tag, std::initializer_list<uxs::db::value>{"1", "2", "3"}));
    return 0;
}

int test_append_to_empty() {
    std::initializer_list<uxs::db::value> ins = {"1", "2", "3"};
    {
        uxs::db::value v;
        v.append(uxs::db::array_tag, ins);
        CHECK_ARRAY(v, ins.size(), ins.begin());
    }
    {
        uxs::db::value v(uxs::db::array_tag);
        v.append(uxs::db::array_tag, ins);
        CHECK_ARRAY(v, ins.size(), ins.begin());
    }
    return 0;
}

int test_append_no_realloc() {
    std::initializer_list<uxs::db::value> init = {"1", "2", "3", "4", "5"};
    std::initializer_list<uxs::db::value> ins = {"6", "7", "8"};
    uxs::db::value v(init);
    v.reserve(uxs::db::array_tag, 10);
    std::initializer_list<uxs::db::value> tst = {"1", "2", "3", "4", "5", "6", "7", "8"};
    auto r = v.as_array();
    v.append(uxs::db::array_tag, ins);
    VERIFY(r.data() == v.as_array().data());
    CHECK_ARRAY(v, tst.size(), tst.begin());
    return 0;
}

int test_append_needs_realloc() {
    std::initializer_list<uxs::db::value> init = {"1", "2", "3", "4", "5"};
    std::initializer_list<uxs::db::value> ins = {"10", "11", "12", "13", "14", "15", "16"};
    uxs::db::value v(init);
    std::initializer_list<uxs::db::value> tst = {"1", "2", "3", "4", "5", "10", "11", "12", "13", "14", "15", "16"};
    auto r = v.as_array();
    v.append(uxs::db::array_tag, ins);
    VERIFY(r.data() != v.as_array().data());
    CHECK_ARRAY(v, tst.size(), tst.begin());
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "db::value", test_not_an_array);
ADD_TEST_CASE("", "db::value", test_append_to_empty);
ADD_TEST_CASE("", "db::value", test_append_no_realloc);
ADD_TEST_CASE("", "db::value", test_append_needs_realloc);

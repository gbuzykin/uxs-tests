#include "uxs_testsuite/db_value_tests.h"

#include <list>
#include <vector>

using namespace uxs_testsuite;

namespace {

int test_range_empty() {
    uxs::db::value v(uxs::db::array_tag, 0, "10");
    VERIFY(v.as_array().data() == nullptr);
    CHECK_ARRAY_EMPTY(v);
    return 0;
}

int test_range_not_empty() {
    std::initializer_list<uxs::db::value> tst = {"10", "10", "10", "10", "10"};
    uxs::db::value v(uxs::db::array_tag, 5, "10");
    CHECK_ARRAY(v, tst.size(), tst.begin());
    return 0;
}

int test_range_make_array_empty() {
    uxs::db::value v(uxs::db::array_tag, 0, "10");
    VERIFY(v.as_array().data() == nullptr);
    CHECK_ARRAY_EMPTY(v);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "db::value", test_range_empty);
ADD_TEST_CASE("", "db::value", test_range_not_empty);
ADD_TEST_CASE("", "db::value", test_range_make_array_empty);

#include "uxs_tests/db_value_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

int test_copy_from_empty() {
    uxs::db::value v_from(uxs::db::object_tag);
    uxs::db::value v(v_from);
    CHECK_OBJECT_EMPTY(v);
    return 0;
}

int test_copy_from_not_empty() {
    std::initializer_list<uxs::db::value> init = {{"1", "A"}, {"2", "B"}, {"3", "C"}, {"4", "D"}, {"5", "E"}};
    uxs::db::value v_from(init);
    uxs::db::value v(v_from);
    CHECK_OBJECT(v, init);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "db::value", test_copy_from_empty);
ADD_TEST_CASE("", "db::value", test_copy_from_not_empty);

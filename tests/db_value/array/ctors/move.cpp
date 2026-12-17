#include "uxs_testsuite/db_value_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

// NOLINTBEGIN(bugprone-use-after-move)
namespace {

int test_move_from_empty() {
    uxs::db::value v_from(uxs::db::array_tag);
    uxs::db::value v(std::move(v_from));
    VERIFY(v.as_array().data() == nullptr);
    CHECK_ARRAY_EMPTY(v);
    VERIFY(v_from.is_null());
    return 0;
}

int test_move_from_not_empty() {
    std::initializer_list<uxs::db::value> init = {"1", "2", "3", "4", "5"};
    uxs::db::value v_from(init);
    uxs::db::value v(std::move(v_from));
    CHECK_ARRAY(v, init.size(), init.begin());
    VERIFY(v_from.is_null());
    return 0;
}

}  // namespace
// NOLINTEND(bugprone-use-after-move)

ADD_TEST_CASE("", "db::value", test_move_from_empty);
ADD_TEST_CASE("", "db::value", test_move_from_not_empty);

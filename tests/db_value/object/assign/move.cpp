#include "uxs_tests/db_value_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

// NOLINTBEGIN(bugprone-use-after-move)
namespace {

int test_move_empty_to_empty() {
    uxs::db::value v(uxs::db::object_tag);
    uxs::db::value v_from(uxs::db::object_tag);
    v = std::move(v_from);
    CHECK_OBJECT_EMPTY(v);
    VERIFY(v_from.is_null());
    return 0;
}

int test_move_not_empty_to_empty() {
    std::initializer_list<uxs::db::value> init = {{"1", "A"}, {"2", "B"}, {"3", "C"}, {"4", "D"}, {"5", "E"}};
    uxs::db::value v(uxs::db::object_tag);
    uxs::db::value v_from(init);
    v = std::move(v_from);
    CHECK_OBJECT(v, init);
    VERIFY(v_from.is_null());
    return 0;
}

int test_move_not_empty_to_not_empty() {
    std::initializer_list<uxs::db::value> init = {{"1", "A"}, {"2", "B"}, {"3", "C"}, {"4", "D"},
                                                  {"5", "E"}, {"6", "F"}, {"7", "G"}};
    std::initializer_list<uxs::db::value> init2 = {{"11", "a"}, {"12", "b"}, {"13", "c"}, {"14", "d"}, {"15", "e"}};
    uxs::db::value v(init);
    uxs::db::value v_from(init2);
    v = std::move(v_from);
    CHECK_OBJECT(v, init2);
    VERIFY(v_from.is_null());
    return 0;
}

int test_move_empty_to_not_empty() {
    std::initializer_list<uxs::db::value> init = {{"1", "A"}, {"2", "B"}, {"3", "C"}, {"4", "D"}, {"5", "E"}};
    uxs::db::value v(init);
    uxs::db::value v_from(uxs::db::object_tag);
    v = std::move(v_from);
    CHECK_OBJECT_EMPTY(v);
    VERIFY(v_from.is_null());
    return 0;
}

}  // namespace
// NOLINTEND(bugprone-use-after-move)

ADD_TEST_CASE("", "db::value", test_move_empty_to_empty);
ADD_TEST_CASE("", "db::value", test_move_not_empty_to_empty);
ADD_TEST_CASE("", "db::value", test_move_not_empty_to_not_empty);
ADD_TEST_CASE("", "db::value", test_move_empty_to_not_empty);

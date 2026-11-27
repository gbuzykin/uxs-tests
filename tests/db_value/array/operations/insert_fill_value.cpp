#include "uxs_testsuite/db_value_tests.h"

#include <initializer_list>
#include <list>
#include <vector>

using namespace uxs_testsuite;

namespace {

int test_not_an_array() {
    uxs::db::value v("1");
    MUST_THROW(v.insert(0, 3, "10"));
    return 0;
}

int test_insert_empty() {
    std::initializer_list<uxs::db::value> tst = {"10", "10", "10"};
    {
        uxs::db::value v;
        // insert empty
        v.insert(v.size(), 0, "10");
        CHECK_ARRAY_EMPTY(v);
        // insert empty to not empty :
        v.insert(v.size(), 3, "10");  // prepare not empty
        CHECK_ARRAY(v, tst.size(), tst.begin());
        // back
        v.insert(v.size(), 0, "10");
        CHECK_ARRAY(v, tst.size(), tst.begin());
        // mid
        v.insert(1, 0, "10");
        CHECK_ARRAY(v, tst.size(), tst.begin());
        // front
        v.insert(0, 0, "10");
        CHECK_ARRAY(v, tst.size(), tst.begin());
    }
    {
        uxs::db::value v(uxs::db::array_tag);
        // insert empty
        v.insert(v.size(), 0, "10");
        CHECK_ARRAY_EMPTY(v);
        // insert empty to not empty :
        v.insert(v.size(), 3, "10");  // prepare not empty
        CHECK_ARRAY(v, tst.size(), tst.begin());
        // back
        v.insert(v.size(), 0, "10");
        CHECK_ARRAY(v, tst.size(), tst.begin());
        // mid
        v.insert(1, 0, "10");
        CHECK_ARRAY(v, tst.size(), tst.begin());
        // front
        v.insert(0, 0, "10");
        CHECK_ARRAY(v, tst.size(), tst.begin());
    }
    return 0;
}

int test_insert_no_realloc() {
    std::initializer_list<uxs::db::value> init = {"1", "2", "3", "4", "5"};
    {  // back
        uxs::db::value v(init);
        std::initializer_list<uxs::db::value> tst = {"1", "2", "3", "4", "5", "10", "10", "10"};
        v.reserve(uxs::db::array_tag, 10);
        auto r = v.as_array();
        v.insert(v.size(), 3, "10");
        VERIFY(r.data() == v.as_array().data());
        CHECK_ARRAY(v, tst.size(), tst.begin());
    }
    {  // mid1
        uxs::db::value v(init);
        std::initializer_list<uxs::db::value> tst = {"1", "2", "3", "10", "10", "10", "4", "5"};
        v.reserve(uxs::db::array_tag, 10);
        auto r = v.as_array();
        v.insert(3, 3, "10");
        VERIFY(r.data() == v.as_array().data());
        CHECK_ARRAY(v, tst.size(), tst.begin());
    }
    {  // mid2
        uxs::db::value v(init);
        std::initializer_list<uxs::db::value> tst = {"1", "10", "10", "10", "2", "3", "4", "5"};
        v.reserve(uxs::db::array_tag, 10);
        auto r = v.as_array();
        v.insert(1, 3, "10");
        VERIFY(r.data() == v.as_array().data());
        CHECK_ARRAY(v, tst.size(), tst.begin());
    }
    {  // front
        uxs::db::value v(init);
        std::initializer_list<uxs::db::value> tst = {"10", "10", "10", "1", "2", "3", "4", "5"};
        v.reserve(uxs::db::array_tag, 10);
        auto r = v.as_array();
        v.insert(0, 3, "10");
        VERIFY(r.data() == v.as_array().data());
        CHECK_ARRAY(v, tst.size(), tst.begin());
    }
    return 0;
}

int test_insert_needs_realloc() {
    std::initializer_list<uxs::db::value> init = {"1", "2", "3", "4", "5", "6", "7", "8"};
    {  // back
        uxs::db::value v(init);
        std::initializer_list<uxs::db::value> tst = {"1", "2", "3", "4", "5", "6", "7", "8", "10", "10", "10"};
        auto r = v.as_array();
        v.insert(v.size(), 3, "10");
        VERIFY(r.data() != v.as_array().data());
        CHECK_ARRAY(v, tst.size(), tst.begin());
    }
    {  // mid1
        uxs::db::value v(init);
        std::initializer_list<uxs::db::value> tst = {"1", "2", "3", "10", "10", "10", "4", "5", "6", "7", "8"};
        auto r = v.as_array();
        v.insert(3, 3, "10");
        VERIFY(r.data() != v.as_array().data());
        CHECK_ARRAY(v, tst.size(), tst.begin());
    }
    {  // mid2
        uxs::db::value v(init);
        std::initializer_list<uxs::db::value> tst = {"1", "2", "3", "4", "5", "6", "10", "10", "10", "7", "8"};
        auto r = v.as_array();
        v.insert(6, 3, "10");
        VERIFY(r.data() != v.as_array().data());
        CHECK_ARRAY(v, tst.size(), tst.begin());
    }
    {  // front
        uxs::db::value v(init);
        std::initializer_list<uxs::db::value> tst = {"10", "10", "10", "1", "2", "3", "4", "5", "6", "7", "8"};
        auto r = v.as_array();
        v.insert(0, 3, "10");
        VERIFY(r.data() != v.as_array().data());
        CHECK_ARRAY(v, tst.size(), tst.begin());
    }
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "db::value", test_not_an_array);
ADD_TEST_CASE("", "db::value", test_insert_empty);
ADD_TEST_CASE("", "db::value", test_insert_no_realloc);
ADD_TEST_CASE("", "db::value", test_insert_needs_realloc);

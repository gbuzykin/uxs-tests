#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/set.h>

#include <functional>
#include <initializer_list>
#include <vector>

using namespace uxs_testsuite;

namespace {

template<typename Ty, typename Src>
int test_insert_empty() {
    TestAllocator<void> al;

    {
        uxs::set<TestType, std::less<TestType>, TestAllocator<TestType>> s(al);
        Src ins = {1, 1, 2, 3, 3};
        std::initializer_list<int> tst = {1, 2, 3};
        // insert empty
        s.insert(ins.begin(), ins.begin());
        CHECK_EMPTY(s);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 5 : 0));
        VERIFY(al.get_alloc_detected() == 0);
        // insert empty to not empty :
        s.insert(ins.begin(), ins.end());  // prepare not empty
        CHECK(s, tst);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 8 : 3));
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 3);
        s.insert(ins.begin(), ins.begin());
        CHECK(s, tst);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 8 : 3));
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 3);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_insert() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5, 6, 7, 8};
        uxs::set<TestType, std::less<TestType>, TestAllocator<TestType>> s(init, al);
        Src ins = {6, 6, 7, 8, 8};
        s.insert(ins.begin(), ins.end());
        CHECK(s, tst);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 18 : 13));
        VERIFY(al.get_alloc_detected() == 10);
        VERIFY(al.get_alloc_count() == 8);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_insert_empty_assignable() { return test_insert_empty<TestType, std::vector<TestType>>(); }
int test_insert_assignable() { return test_insert<TestType, std::vector<TestType>>(); }
int test_insert_empty_not_assignable() { return test_insert_empty<TestType, std::vector<int>>(); }
int test_insert_not_assignable() { return test_insert<TestType, std::vector<int>>(); }

}  // namespace

ADD_TEST_CASE("", "set", test_insert_empty_assignable);
ADD_TEST_CASE("", "set", test_insert_assignable);
ADD_TEST_CASE("", "set", test_insert_empty_not_assignable);
ADD_TEST_CASE("", "set", test_insert_not_assignable);

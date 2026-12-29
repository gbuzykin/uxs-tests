#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>

#include <functional>
#include <initializer_list>
#include <vector>

using namespace uxs_testsuite;

namespace {

template<typename Ty, typename Src>
int test_insert_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {1, 2, 3};
        uxs::multiset<TestType, std::less<TestType>, TestAllocator<TestType>> ms(al);
        Src ins = {1, 2, 3};
        // insert empty
        ms.insert(ins.begin(), ins.begin());
        CHECK_EMPTY(ms);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 3 : 0));
        VERIFY(al.get_alloc_detected() == 0);
        // insert empty to not empty :
        ms.insert(ins.begin(), ins.end());  // prepare not empty
        CHECK(ms, tst);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 6 : 3));
        VERIFY(al.get_alloc_detected() == 3);
        VERIFY(al.get_alloc_count() == 3);
        ms.insert(ins.begin(), ins.begin());
        CHECK(ms, tst);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 6 : 3));
        VERIFY(al.get_alloc_detected() == 3);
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
        uxs::multiset<TestType, std::less<TestType>, TestAllocator<TestType>> ms(init, al);
        Src ins = {6, 7, 8};
        ms.insert(ins.begin(), ins.end());
        CHECK(ms, tst);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 16 : 13));
        VERIFY(al.get_alloc_detected() == 8);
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

ADD_TEST_CASE("", "multiset", test_insert_empty_assignable);
ADD_TEST_CASE("", "multiset", test_insert_assignable);
ADD_TEST_CASE("", "multiset", test_insert_empty_not_assignable);
ADD_TEST_CASE("", "multiset", test_insert_not_assignable);

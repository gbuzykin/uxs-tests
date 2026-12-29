#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/set.h>

#include <functional>
#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_insert_empty() {
    TestAllocator<void> al;

    {
        uxs::set<TestType, std::less<TestType>, TestAllocator<TestType>> s(al);
        std::initializer_list<int> tst = {1, 2, 3};
        std::initializer_list<Ty> ins;
        std::initializer_list<Ty> ins2 = {1, 2, 2, 3};
        // insert empty to empty
        s.insert(ins);
        CHECK_EMPTY(s);
        VERIFY(Ty::instance_count == 4);
        VERIFY(al.get_alloc_detected() == 0);
        // insert empty to not empty :
        s.insert(ins2);  // prepare not empty
        CHECK(s, tst);
        VERIFY(Ty::instance_count == 7);
        VERIFY(al.get_alloc_detected() == 4);
        VERIFY(al.get_alloc_count() == 3);
        s.insert(ins);
        CHECK(s, tst);
        VERIFY(Ty::instance_count == 7);
        VERIFY(al.get_alloc_detected() == 4);
        VERIFY(al.get_alloc_count() == 3);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_insert() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5, 6, 7, 8};
        uxs::set<TestType, std::less<TestType>, TestAllocator<TestType>> s(init, al);
        std::initializer_list<Ty> ins = {2, 6, 7, 7, 8};
        s.insert(ins);
        CHECK(s, tst);
        VERIFY(Ty::instance_count == 18);
        VERIFY(al.get_alloc_detected() == 10);
        VERIFY(al.get_alloc_count() == 8);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "set", test_insert_empty);
ADD_TEST_CASE("", "set", test_insert);

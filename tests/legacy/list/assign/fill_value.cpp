#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_value_empty_to_empty() {
    TestAllocator<void> al;

    {
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        l.assign(0, 10);
        CHECK_EMPTY(l);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_value_not_empty_to_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {10, 10, 10, 10, 10};
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        l.assign(5, 10);
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_value_more() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {20, 20, 20, 20, 20, 20, 20};
        uxs::list<Ty, TestAllocator<Ty>> l(5, 10, al);
        l.assign(7, 20);
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 7);
        VERIFY(Ty::not_empty_count == 7);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 7);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_value_less() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {20, 20, 20, 20, 20};
        uxs::list<Ty, TestAllocator<Ty>> l(7, 10, al);
        l.assign(5, 20);
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_value_same_amount() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {20, 20, 20, 20, 20};
        uxs::list<Ty, TestAllocator<Ty>> l(5, 10, al);
        l.assign(5, 20);
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_value_empty_to_not_empty() {
    TestAllocator<void> al;

    {
        uxs::list<Ty, TestAllocator<Ty>> l(5, 10, al);
        l.assign(0, 20);
        CHECK_EMPTY(l);
        VERIFY(Ty::instance_count == 0);
        VERIFY(Ty::not_empty_count == 0);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_value_empty_to_empty);
ADD_TEST_CASE("", "list", test_value_not_empty_to_empty);
ADD_TEST_CASE("", "list", test_value_more);
ADD_TEST_CASE("", "list", test_value_less);
ADD_TEST_CASE("", "list", test_value_same_amount);
ADD_TEST_CASE("", "list", test_value_empty_to_not_empty);

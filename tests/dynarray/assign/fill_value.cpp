#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_value_empty_to_empty() {
    TestAllocator<void> al;

    {
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v.assign(0, 10);
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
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
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v.assign(5, 10);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_value_more_no_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {20, 20, 20, 20, 20, 20, 20};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(5, 10, al);
        v.reserve(10);
        al.reset_alloc_detected();
        v.assign(7, 20);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 7);
        VERIFY(Ty::not_empty_count == 7);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty>
int test_value_more_needs_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {20, 20, 20, 20, 20, 20, 20};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(5, 10, al);
        al.reset_alloc_detected();
        v.assign(7, 20);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 7);
        VERIFY(Ty::not_empty_count == 7);
        VERIFY(al.get_alloc_detected() == v.capacity());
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
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(7, 10, al);
        v.assign(5, 20);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == v.capacity());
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
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(5, 10, al);
        v.assign(5, 20);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_value_empty_to_not_empty() {
    TestAllocator<void> al;

    {
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(5, 10, al);
        v.assign(0, 20);
        CHECK_EMPTY(v);
        VERIFY(Ty::instance_count == 0);
        VERIFY(Ty::not_empty_count == 0);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_value_more_needs_realloc_nothrow_move() { return test_value_more_needs_realloc<TestType>(); }
int test_value_more_needs_realloc_throwing_move() { return test_value_more_needs_realloc<TestThrowingMoveType>(); }

}  // namespace

ADD_TEST_CASE("", "dynarray", test_value_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_value_not_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_value_more_no_realloc);
ADD_TEST_CASE("", "dynarray", test_value_more_needs_realloc_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_value_more_needs_realloc_throwing_move);
ADD_TEST_CASE("", "dynarray", test_value_less);
ADD_TEST_CASE("", "dynarray", test_value_same_amount);
ADD_TEST_CASE("", "dynarray", test_value_empty_to_not_empty);

#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty>
int test_reserve_empty() {
    TestAllocator<void> al;

    {
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v.reserve(0);
        VERIFY(v.capacity() == 0);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
        v.reserve(10);
        CHECK_EMPTY(v);
        VERIFY(v.capacity() >= 10);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty>
int test_reserve_more() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        std::size_t cap = v.capacity() + 10;
        v.reserve(cap);
        CHECK(v, init);
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.capacity() >= cap);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == v.capacity());
        VERIFY(al.get_alloc_count() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty>
int test_reserve_less() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.reserve(v.capacity() + 10);
        al.reset_alloc_detected();

        std::size_t cap = v.capacity();
        v.reserve(cap);
        CHECK(v, init);
        VERIFY(v.capacity() == cap);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 0);
        v.reserve(7);
        CHECK(v, init);
        VERIFY(v.capacity() == cap);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 0);
        v.reserve(3);
        CHECK(v, init);
        VERIFY(v.capacity() == cap);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 0);
        v.reserve(0);
        CHECK(v, init);
        VERIFY(v.capacity() == cap);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_reserve_empty_nothrow_move() { return test_reserve_empty<TestType>(); }
int test_reserve_more_nothrow_move() { return test_reserve_more<TestType>(); }
int test_reserve_less_nothrow_move() { return test_reserve_less<TestType>(); }
int test_reserve_empty_throwing_move() { return test_reserve_empty<TestThrowingMoveType>(); }
int test_reserve_more_throwing_move() { return test_reserve_more<TestThrowingMoveType>(); }
int test_reserve_less_throwing_move() { return test_reserve_less<TestThrowingMoveType>(); }

}  // namespace

ADD_TEST_CASE("", "dynarray", test_reserve_empty_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_reserve_more_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_reserve_less_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_reserve_empty_throwing_move);
ADD_TEST_CASE("", "dynarray", test_reserve_more_throwing_move);
ADD_TEST_CASE("", "dynarray", test_reserve_less_throwing_move);

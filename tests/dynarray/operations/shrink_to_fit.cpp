#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty>
int test_shrink_to_fit_empty() {
    TestAllocator<void> al;

    {
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v.shrink_to_fit();
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_detected() == 0);
    return 0;
}

template<typename Ty>
int test_shrink_to_fit_not_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.reserve(v.capacity() + 10);
        al.reset_alloc_detected();

        v.shrink_to_fit();
        CHECK(v, init);
        VERIFY(v.capacity() == v.size());
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == v.size());
        v.shrink_to_fit();
        CHECK(v, init);
        VERIFY(v.capacity() == v.size());
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == v.size());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty>
int test_shrink_to_fit_not_empty_but_cleared() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();

        v.clear();
        v.shrink_to_fit();
        VERIFY(v.capacity() == 0);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_shrink_to_fit_empty_nothrow_move() { return test_shrink_to_fit_empty<TestType>(); }
int test_shrink_to_fit_not_empty_nothrow_move() { return test_shrink_to_fit_not_empty<TestType>(); }
int test_shrink_to_fit_not_empty_but_cleared_nothrow_move() {
    return test_shrink_to_fit_not_empty_but_cleared<TestType>();
}
int test_shrink_to_fit_empty_throwing_move() { return test_shrink_to_fit_empty<TestThrowingMoveType>(); }
int test_shrink_to_fit_not_empty_throwing_move() { return test_shrink_to_fit_not_empty<TestThrowingMoveType>(); }
int test_shrink_to_fit_not_empty_but_cleared_throwing_move() {
    return test_shrink_to_fit_not_empty_but_cleared<TestThrowingMoveType>();
}

}  // namespace

ADD_TEST_CASE("", "dynarray", test_shrink_to_fit_empty_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_shrink_to_fit_not_empty_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_shrink_to_fit_not_empty_but_cleared_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_shrink_to_fit_empty_throwing_move);
ADD_TEST_CASE("", "dynarray", test_shrink_to_fit_not_empty_throwing_move);
ADD_TEST_CASE("", "dynarray", test_shrink_to_fit_not_empty_but_cleared_throwing_move);

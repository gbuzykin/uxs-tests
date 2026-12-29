#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_initializer_empty_to_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init;
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v = init;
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
int test_initializer_not_empty_to_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v = init;
        CHECK(v, init);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_initializer_more_no_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15, 16, 17};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.reserve(10);
        al.reset_alloc_detected();
        v = init2;
        CHECK(v, init2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 19);
        VERIFY(Ty::not_empty_count == 19);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty>
int test_initializer_more_needs_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15, 16, 17};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        v = init2;
        CHECK(v, init2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 19);
        VERIFY(Ty::not_empty_count == 19);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_initializer_less() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v = init2;
        CHECK(v, init2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 17);
        VERIFY(Ty::not_empty_count == 17);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_initializer_same_amount() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v = init2;
        CHECK(v, init2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 15);
        VERIFY(Ty::not_empty_count == 15);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_initializer_empty_to_not_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2;
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v = init2;
        CHECK_EMPTY(v);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_initializer_assign_func() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.assign(init2);
        CHECK(v, init2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 17);
        VERIFY(Ty::not_empty_count == 17);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_initializer_more_needs_realloc_nothrow_move() { return test_initializer_more_needs_realloc<TestType>(); }
int test_initializer_more_needs_realloc_throwing_move() {
    return test_initializer_more_needs_realloc<TestThrowingMoveType>();
}

}  // namespace

ADD_TEST_CASE("", "dynarray", test_initializer_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_initializer_not_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_initializer_more_no_realloc);
ADD_TEST_CASE("", "dynarray", test_initializer_more_needs_realloc_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_initializer_more_needs_realloc_throwing_move);
ADD_TEST_CASE("", "dynarray", test_initializer_less);
ADD_TEST_CASE("", "dynarray", test_initializer_same_amount);
ADD_TEST_CASE("", "dynarray", test_initializer_empty_to_not_empty);

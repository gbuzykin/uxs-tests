#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_resize_empty_to_empty() {
    TestAllocator<void> al;

    {
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v.resize(0);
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
int test_resize_not_empty_to_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {0, 0, 0, 0, 0};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v.resize(5);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 0);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_resize_more_no_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5, 0, 0};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.reserve(10);
        al.reset_alloc_detected();
        v.resize(7);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty>
int test_resize_more_needs_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5, 0, 0};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        v.resize(7);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_resize_less() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.resize(5);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(Ty::not_empty_count == 12);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_resize_same_amount() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.resize(5);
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
int test_resize_empty_to_not_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.resize(0);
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
int test_resize_value_empty_to_empty() {
    TestAllocator<void> al;

    {
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v.resize(0, 10);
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
int test_resize_value_not_empty_to_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {10, 10, 10, 10, 10};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v.resize(5, 10);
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
int test_resize_value_more_no_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5, 10, 10};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.reserve(10);
        al.reset_alloc_detected();
        v.resize(7, 10);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(Ty::not_empty_count == 12);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty>
int test_resize_value_more_needs_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5, 10, 10};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        v.resize(7, 10);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(Ty::not_empty_count == 12);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_resize_value_less() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.resize(5, 10);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(Ty::not_empty_count == 12);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_resize_value_same_amount() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.resize(5, 10);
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
int test_resize_value_empty_to_not_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.resize(0, 10);
        CHECK_EMPTY(v);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_resize_more_needs_realloc_nothrow_move() { return test_resize_more_needs_realloc<TestType>(); }
int test_resize_more_needs_realloc_throwing_move() { return test_resize_more_needs_realloc<TestThrowingMoveType>(); }

int test_resize_value_more_needs_realloc_nothrow_move() { return test_resize_value_more_needs_realloc<TestType>(); }
int test_resize_value_more_needs_realloc_throwing_move() {
    return test_resize_value_more_needs_realloc<TestThrowingMoveType>();
}

}  // namespace

ADD_TEST_CASE("", "dynarray", test_resize_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_resize_not_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_resize_more_no_realloc);
ADD_TEST_CASE("", "dynarray", test_resize_more_needs_realloc_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_resize_more_needs_realloc_throwing_move);
ADD_TEST_CASE("", "dynarray", test_resize_less);
ADD_TEST_CASE("", "dynarray", test_resize_same_amount);
ADD_TEST_CASE("", "dynarray", test_resize_empty_to_not_empty);
ADD_TEST_CASE("", "dynarray", test_resize_value_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_resize_value_not_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_resize_value_more_no_realloc);
ADD_TEST_CASE("", "dynarray", test_resize_value_more_needs_realloc_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_resize_value_more_needs_realloc_throwing_move);
ADD_TEST_CASE("", "dynarray", test_resize_value_less);
ADD_TEST_CASE("", "dynarray", test_resize_value_same_amount);
ADD_TEST_CASE("", "dynarray", test_resize_value_empty_to_not_empty);

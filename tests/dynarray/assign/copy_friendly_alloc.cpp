#include "uxs_testsuite/dynarray_tests.h"

using namespace uxs_testsuite;

namespace {

template<typename Ty = T>
int test_copy_empty_to_empty() {
    test_allocator<void> al;
    test_allocator<void> al2;

    {
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(al);
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v_from(al2);
        v = v_from;
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(v.get_allocator() == al);
        VERIFY(T::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
        VERIFY(al2.get_alloc_detected() == 0);
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = T>
int test_copy_not_empty_to_empty() {
    test_allocator<void> al;
    test_allocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(al);
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v_from(init, al2);
        v = v_from;
        CHECK(v, init.size(), init.begin());
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al);
        VERIFY(T::instance_count == 15);
        VERIFY(T::not_empty_count == 15);
        VERIFY(al.get_alloc_detected() == v.capacity());
        VERIFY(al2.get_alloc_detected() == v_from.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = T>
int test_copy_more_no_realloc() {
    test_allocator<void> al;
    test_allocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15, 16, 17};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v_from(init2, al2);
        v.reserve(10);
        al.reset_alloc_detected();
        v = v_from;
        CHECK(v, init2.size(), init2.begin());
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al);
        VERIFY(T::instance_count == 26);
        VERIFY(T::not_empty_count == 26);
        VERIFY(al.get_alloc_detected() == 0);
        VERIFY(al2.get_alloc_detected() == v_from.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty>
int test_copy_more_needs_realloc() {
    test_allocator<void> al;
    test_allocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15, 16, 17};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v_from(init2, al2);
        al.reset_alloc_detected();
        v = v_from;
        CHECK(v, init2.size(), init2.begin());
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al);
        VERIFY(T::instance_count == 26);
        VERIFY(T::not_empty_count == 26);
        VERIFY(al.get_alloc_detected() == v.capacity());
        VERIFY(al2.get_alloc_detected() == v_from.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = T>
int test_copy_less() {
    test_allocator<void> al;
    test_allocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v_from(init2, al2);
        v = v_from;
        CHECK(v, init2.size(), init2.begin());
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al);
        VERIFY(T::instance_count == 22);
        VERIFY(T::not_empty_count == 22);
        VERIFY(al.get_alloc_detected() == v.capacity());
        VERIFY(al2.get_alloc_detected() == v_from.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = T>
int test_copy_same_amount() {
    test_allocator<void> al;
    test_allocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v_from(init2, al2);
        v = v_from;
        CHECK(v, init2.size(), init2.begin());
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al);
        VERIFY(T::instance_count == 20);
        VERIFY(T::not_empty_count == 20);
        VERIFY(al.get_alloc_detected() == v.capacity());
        VERIFY(al2.get_alloc_detected() == v_from.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = T>
int test_copy_empty_to_not_empty() {
    test_allocator<void> al;
    test_allocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v_from(al2);
        v = v_from;
        CHECK_EMPTY(v);
        VERIFY(v.get_allocator() == al);
        VERIFY(T::instance_count == 5);
        VERIFY(T::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == v.capacity());
        VERIFY(al2.get_alloc_detected() == 0);
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

int test_copy_more_needs_realloc_nothrow_move() { return test_copy_more_needs_realloc<T>(); }
int test_copy_more_needs_realloc_throwing_move() { return test_copy_more_needs_realloc<T_ThrowingMove>(); }

}  // namespace

ADD_TEST_CASE("", "dynarray", test_copy_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_copy_not_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_copy_more_no_realloc);
ADD_TEST_CASE("", "dynarray", test_copy_more_needs_realloc_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_copy_more_needs_realloc_throwing_move);
ADD_TEST_CASE("", "dynarray", test_copy_less);
ADD_TEST_CASE("", "dynarray", test_copy_same_amount);
ADD_TEST_CASE("", "dynarray", test_copy_empty_to_not_empty);

#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_resize_empty_to_empty() {
    TestAllocator<void> al;

    {
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        l.resize(0);
        CHECK_EMPTY(l);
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
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        l.resize(5);
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 0);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_resize_more() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5, 0, 0};
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        l.resize(7);
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 12);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 7);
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
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        l.resize(5);
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 12);
        VERIFY(Ty::not_empty_count == 12);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 5);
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
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        l.resize(5);
        CHECK(l, init);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 5);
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
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        l.resize(0);
        CHECK_EMPTY(l);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_resize_value_empty_to_empty() {
    TestAllocator<void> al;

    {
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        l.resize(0, 10);
        CHECK_EMPTY(l);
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
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        l.resize(5, 10);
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
int test_resize_value_more() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5, 10, 10};
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        l.resize(7, 10);
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 12);
        VERIFY(Ty::not_empty_count == 12);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 7);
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
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        l.resize(5, 10);
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 12);
        VERIFY(Ty::not_empty_count == 12);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 5);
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
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        l.resize(5, 10);
        CHECK(l, init);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 5);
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
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        l.resize(0, 10);
        CHECK_EMPTY(l);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_resize_empty_to_empty);
ADD_TEST_CASE("", "list", test_resize_not_empty_to_empty);
ADD_TEST_CASE("", "list", test_resize_more);
ADD_TEST_CASE("", "list", test_resize_less);
ADD_TEST_CASE("", "list", test_resize_same_amount);
ADD_TEST_CASE("", "list", test_resize_empty_to_not_empty);
ADD_TEST_CASE("", "list", test_resize_value_empty_to_empty);
ADD_TEST_CASE("", "list", test_resize_value_not_empty_to_empty);
ADD_TEST_CASE("", "list", test_resize_value_more);
ADD_TEST_CASE("", "list", test_resize_value_less);
ADD_TEST_CASE("", "list", test_resize_value_same_amount);
ADD_TEST_CASE("", "list", test_resize_value_empty_to_not_empty);

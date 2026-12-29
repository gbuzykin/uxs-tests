#include "uxs_tests/dynarray_tests.h"

#include <uxs/iterator.h>

#include <initializer_list>
#include <list>
#include <vector>

using namespace uxs_testsuite;

namespace {

template<typename Ty, typename Src>
int test_range_empty_to_empty() {
    TestAllocator<void> al;

    {
        Src src;
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v.assign(src.begin(), src.end());
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_not_empty_to_empty() {
    TestAllocator<void> al;

    {
        Src src = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        v.assign(src.begin(), src.end());
        CHECK(v, src);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY((est::is_random_access_iterator<typename Src::iterator>::value ? al.get_alloc_detected() :
                                                                                al.get_alloc_count()) == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_more_no_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src = {11, 12, 13, 14, 15, 16, 17};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.reserve(10);
        al.reset_alloc_detected();
        v.assign(src.begin(), src.end());
        CHECK(v, src);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 19);
        VERIFY(Ty::not_empty_count == 19);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_more_needs_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src = {11, 12, 13, 14, 15, 16, 17};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        v.assign(src.begin(), src.end());
        CHECK(v, src);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 19);
        VERIFY(Ty::not_empty_count == 19);
        VERIFY((est::is_random_access_iterator<typename Src::iterator>::value ? al.get_alloc_detected() :
                                                                                al.get_alloc_count()) == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_less() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        Src src = {11, 12, 13, 14, 15};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.assign(src.begin(), src.end());
        CHECK(v, src);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 17);
        VERIFY(Ty::not_empty_count == 17);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_same_amount() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src = {11, 12, 13, 14, 15};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.assign(src.begin(), src.end());
        CHECK(v, src);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 15);
        VERIFY(Ty::not_empty_count == 15);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_empty_to_not_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src;
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.assign(src.begin(), src.end());
        CHECK_EMPTY(v);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_range_empty_to_empty_random_access_range() {
    return test_range_empty_to_empty<TestType, std::vector<TestType>>();
}
int test_range_not_empty_to_empty_random_access_range() {
    return test_range_not_empty_to_empty<TestType, std::vector<TestType>>();
}
int test_range_more_no_realloc_random_access_range() {
    return test_range_more_no_realloc<TestType, std::vector<TestType>>();
}
int test_range_more_needs_realloc_random_access_range_nothrow_move() {
    return test_range_more_needs_realloc<TestType, std::vector<TestType>>();
}
int test_range_more_needs_realloc_random_access_range_throwing_move() {
    return test_range_more_needs_realloc<TestThrowingMoveType, std::vector<TestThrowingMoveType>>();
}
int test_range_less_random_access_range() { return test_range_less<TestType, std::vector<TestType>>(); }
int test_range_same_amount_random_access_range() { return test_range_same_amount<TestType, std::vector<TestType>>(); }
int test_range_empty_to_not_empty_random_access_range() {
    return test_range_empty_to_not_empty<TestType, std::vector<TestType>>();
}

int test_range_empty_to_empty_generic_input_range() {
    return test_range_empty_to_empty<TestType, std::list<TestType>>();
}
int test_range_not_empty_to_empty_generic_input_range() {
    return test_range_not_empty_to_empty<TestType, std::list<TestType>>();
}
int test_range_more_no_realloc_generic_input_range() {
    return test_range_more_no_realloc<TestType, std::list<TestType>>();
}
int test_range_more_needs_realloc_generic_input_range_nothrow_move() {
    return test_range_more_needs_realloc<TestType, std::list<TestType>>();
}
int test_range_more_needs_realloc_generic_input_range_throwing_move() {
    return test_range_more_needs_realloc<TestThrowingMoveType, std::list<TestThrowingMoveType>>();
}
int test_range_less_generic_input_range() { return test_range_less<TestType, std::list<TestType>>(); }
int test_range_same_amount_generic_input_range() { return test_range_same_amount<TestType, std::list<TestType>>(); }
int test_range_empty_to_not_empty_generic_input_range() {
    return test_range_empty_to_not_empty<TestType, std::list<TestType>>();
}

}  // namespace

ADD_TEST_CASE("", "dynarray", test_range_empty_to_empty_random_access_range);
ADD_TEST_CASE("", "dynarray", test_range_not_empty_to_empty_random_access_range);
ADD_TEST_CASE("", "dynarray", test_range_more_no_realloc_random_access_range);
ADD_TEST_CASE("", "dynarray", test_range_more_needs_realloc_random_access_range_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_range_more_needs_realloc_random_access_range_throwing_move);
ADD_TEST_CASE("", "dynarray", test_range_less_random_access_range);
ADD_TEST_CASE("", "dynarray", test_range_same_amount_random_access_range);
ADD_TEST_CASE("", "dynarray", test_range_empty_to_not_empty_random_access_range);

ADD_TEST_CASE("", "dynarray", test_range_empty_to_empty_generic_input_range);
ADD_TEST_CASE("", "dynarray", test_range_not_empty_to_empty_generic_input_range);
ADD_TEST_CASE("", "dynarray", test_range_more_no_realloc_generic_input_range);
ADD_TEST_CASE("", "dynarray", test_range_more_needs_realloc_generic_input_range_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_range_more_needs_realloc_generic_input_range_throwing_move);
ADD_TEST_CASE("", "dynarray", test_range_less_generic_input_range);
ADD_TEST_CASE("", "dynarray", test_range_same_amount_generic_input_range);
ADD_TEST_CASE("", "dynarray", test_range_empty_to_not_empty_generic_input_range);

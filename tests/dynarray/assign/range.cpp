#include "uxs_testsuite/dynarray_tests.h"

#include <list>
#include <vector>

using namespace uxs_testsuite;

namespace {

template<typename Ty, typename Src>
int test_range_empty_to_empty() {
    test_allocator<void> al;

    {
        Src src;
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(al);
        v.assign(src.begin(), src.end());
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(T::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_not_empty_to_empty() {
    test_allocator<void> al;

    {
        Src src = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(al);
        v.assign(src.begin(), src.end());
        CHECK(v, src.size(), src.begin());
        VERIFY(v.capacity() >= v.size());
        VERIFY(T::instance_count == 10);
        VERIFY(T::not_empty_count == 10);
        VERIFY((est::is_random_access_iterator<typename Src::iterator>::value ? al.get_alloc_detected() :
                                                                                al.get_alloc_count()) == v.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_more_no_realloc() {
    test_allocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src = {11, 12, 13, 14, 15, 16, 17};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        v.reserve(10);
        al.reset_alloc_detected();
        v.assign(src.begin(), src.end());
        CHECK(v, src.size(), src.begin());
        VERIFY(v.capacity() >= v.size());
        VERIFY(T::instance_count == 19);
        VERIFY(T::not_empty_count == 19);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_more_needs_realloc() {
    test_allocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src = {11, 12, 13, 14, 15, 16, 17};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        v.assign(src.begin(), src.end());
        CHECK(v, src.size(), src.begin());
        VERIFY(v.capacity() >= v.size());
        VERIFY(T::instance_count == 19);
        VERIFY(T::not_empty_count == 19);
        VERIFY((est::is_random_access_iterator<typename Src::iterator>::value ? al.get_alloc_detected() :
                                                                                al.get_alloc_count()) == v.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_less() {
    test_allocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        Src src = {11, 12, 13, 14, 15};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        v.assign(src.begin(), src.end());
        CHECK(v, src.size(), src.begin());
        VERIFY(v.capacity() >= v.size());
        VERIFY(T::instance_count == 17);
        VERIFY(T::not_empty_count == 17);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_same_amount() {
    test_allocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src = {11, 12, 13, 14, 15};
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        v.assign(src.begin(), src.end());
        CHECK(v, src.size(), src.begin());
        VERIFY(v.capacity() >= v.size());
        VERIFY(T::instance_count == 15);
        VERIFY(T::not_empty_count == 15);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty, typename Src>
int test_range_empty_to_not_empty() {
    test_allocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src;
        uxs::dynarray<Ty, 0, test_allocator<Ty>> v(init, al);
        v.assign(src.begin(), src.end());
        CHECK_EMPTY(v);
        VERIFY(T::instance_count == 5);
        VERIFY(T::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(T::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_range_empty_to_empty_random_access_range() { return test_range_empty_to_empty<T, std::vector<T>>(); }
int test_range_not_empty_to_empty_random_access_range() { return test_range_not_empty_to_empty<T, std::vector<T>>(); }
int test_range_more_no_realloc_random_access_range() { return test_range_more_no_realloc<T, std::vector<T>>(); }
int test_range_more_needs_realloc_random_access_range_nothrow_move() {
    return test_range_more_needs_realloc<T, std::vector<T>>();
}
int test_range_more_needs_realloc_random_access_range_throwing_move() {
    return test_range_more_needs_realloc<T_ThrowingMove, std::vector<T_ThrowingMove>>();
}
int test_range_less_random_access_range() { return test_range_less<T, std::vector<T>>(); }
int test_range_same_amount_random_access_range() { return test_range_same_amount<T, std::vector<T>>(); }
int test_range_empty_to_not_empty_random_access_range() { return test_range_empty_to_not_empty<T, std::vector<T>>(); }

int test_range_empty_to_empty_generic_input_range() { return test_range_empty_to_empty<T, std::list<T>>(); }
int test_range_not_empty_to_empty_generic_input_range() { return test_range_not_empty_to_empty<T, std::list<T>>(); }
int test_range_more_no_realloc_generic_input_range() { return test_range_more_no_realloc<T, std::list<T>>(); }
int test_range_more_needs_realloc_generic_input_range_nothrow_move() {
    return test_range_more_needs_realloc<T, std::list<T>>();
}
int test_range_more_needs_realloc_generic_input_range_throwing_move() {
    return test_range_more_needs_realloc<T_ThrowingMove, std::list<T_ThrowingMove>>();
}
int test_range_less_generic_input_range() { return test_range_less<T, std::list<T>>(); }
int test_range_same_amount_generic_input_range() { return test_range_same_amount<T, std::list<T>>(); }
int test_range_empty_to_not_empty_generic_input_range() { return test_range_empty_to_not_empty<T, std::list<T>>(); }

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

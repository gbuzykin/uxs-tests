#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_emplace_to_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {10};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        auto it = v.emplace(v.end(), 10);
        VERIFY(it == v.begin());
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 1);
        VERIFY(Ty::not_empty_count == 1);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_emplace_no_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst1 = {1, 2, 3, 4, 5, 6};
        std::initializer_list<int> tst2 = {1, 2, 3, 7, 4, 5, 6};
        std::initializer_list<int> tst3 = {8, 1, 2, 3, 7, 4, 5, 6};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        v.reserve(10);
        al.reset_alloc_detected();
        // back
        auto it = v.emplace(v.end(), 6);
        VERIFY(it == v.end() - 1);
        CHECK(v, tst1);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 11);
        VERIFY(al.get_alloc_detected() == 0);
        // mid
        it = v.emplace(v.begin() + 3, 7);
        VERIFY(it == v.begin() + 3);
        CHECK(v, tst2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_detected() == 0);
        // front
        it = v.emplace(v.begin(), 8);
        VERIFY(it == v.begin());
        CHECK(v, tst3);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 13);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty>
int test_emplace_needs_realloc() {
    TestAllocator<void> al;

    {
        // back
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst1 = {1, 2, 3, 4, 5, 6};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        auto it = v.emplace(v.end(), 6);
        VERIFY(it == v.end() - 1);
        CHECK(v, tst1);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 11);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }
    {
        // mid
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        std::initializer_list<int> tst2 = {1, 2, 3, 8, 4, 5, 6, 7};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        auto it = v.emplace(v.begin() + 3, 8);
        VERIFY(it == v.begin() + 3);
        CHECK(v, tst2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 15);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }
    {
        // front
        std::initializer_list<Ty> init = {1, 2, 3, 8, 4, 5, 6, 7, 9};
        std::initializer_list<int> tst3 = {10, 1, 2, 3, 8, 4, 5, 6, 7, 9};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        auto it = v.emplace(v.begin(), 10);
        VERIFY(it == v.begin());
        CHECK(v, tst3);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 19);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_emplace_needs_realloc_nothrow_move() { return test_emplace_needs_realloc<TestType>(); }
int test_emplace_needs_realloc_throwing_move() { return test_emplace_needs_realloc<TestThrowingMoveType>(); }

}  // namespace

ADD_TEST_CASE("", "dynarray", test_emplace_to_empty);
ADD_TEST_CASE("", "dynarray", test_emplace_no_realloc);
ADD_TEST_CASE("", "dynarray", test_emplace_needs_realloc_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_emplace_needs_realloc_throwing_move);

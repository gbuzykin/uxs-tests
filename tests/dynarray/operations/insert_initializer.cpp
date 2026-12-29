#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_insert_empty() {
    TestAllocator<void> al;

    {
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        std::initializer_list<Ty> ins;
        std::initializer_list<Ty> ins2 = {1, 2, 3};
        // insert empty
        auto it = v.insert(v.end(), ins);
        VERIFY(it == v.end());
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(Ty::instance_count == 3);
        VERIFY(al.get_alloc_detected() == 0);
        // insert empty to not empty :
        it = v.insert(v.end(), ins2);  // prepare not empty
        VERIFY(it == v.begin());
        CHECK(v, ins2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 6);
        VERIFY(al.get_alloc_detected() == v.capacity());
        // back
        it = v.insert(v.end(), ins);
        VERIFY(it == v.end());
        CHECK(v, ins2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 6);
        VERIFY(al.get_alloc_detected() == v.capacity());
        // mid
        it = v.insert(v.begin() + 1, ins);
        VERIFY(it == v.begin() + 1);
        CHECK(v, ins2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 6);
        VERIFY(al.get_alloc_detected() == v.capacity());
        // front
        it = v.insert(v.begin(), ins);
        VERIFY(it == v.begin());
        CHECK(v, ins2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 6);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_insert_no_realloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst1 = {1, 2, 3, 4, 5, 6, 7, 8};
        std::initializer_list<int> tst2 = {1, 2, 3, 6, 7, 8, 4, 5, 6, 7, 8};
        std::initializer_list<int> tst3 = {6, 7, 8, 1, 2, 3, 6, 7, 8, 4, 5, 6, 7, 8};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        std::initializer_list<Ty> ins = {6, 7, 8};
        v.reserve(20);
        al.reset_alloc_detected();
        // back
        auto it = v.insert(v.end(), ins);
        VERIFY(it == v.end() - 3);
        CHECK(v, tst1);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 16);
        VERIFY(al.get_alloc_detected() == 0);
        // mid
        it = v.insert(v.begin() + 3, ins);
        VERIFY(it == v.begin() + 3);
        CHECK(v, tst2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 19);
        VERIFY(al.get_alloc_detected() == 0);
        // front
        it = v.insert(v.begin(), ins);
        VERIFY(it == v.begin());
        CHECK(v, tst3);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 22);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_insert_needs_realloc() {
    TestAllocator<void> al;

    {
        // back
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst1 = {1, 2, 3, 4, 5, 6, 7, 8};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        std::initializer_list<Ty> ins = {6, 7, 8};
        al.reset_alloc_detected();
        auto it = v.insert(v.end(), ins);
        VERIFY(it == v.end() - 3);
        CHECK(v, tst1);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 16);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }
    {
        // mid
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7, 8};
        std::initializer_list<int> tst2 = {1, 2, 3, 6, 7, 8, 4, 5, 6, 7, 8};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        std::initializer_list<Ty> ins = {6, 7, 8};
        al.reset_alloc_detected();
        auto it = v.insert(v.begin() + 3, ins);
        VERIFY(it == v.begin() + 3);
        CHECK(v, tst2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 22);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }
    {
        // front
        std::initializer_list<Ty> init = {1, 2, 3, 6, 7, 8, 4, 5, 6, 7, 8};
        std::initializer_list<int> tst3 = {6, 7, 8, 1, 2, 3, 6, 7, 8, 4, 5, 6, 7, 8};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        std::initializer_list<Ty> ins = {6, 7, 8};
        al.reset_alloc_detected();
        auto it = v.insert(v.begin(), ins);
        VERIFY(it == v.begin());
        CHECK(v, tst3);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 28);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_insert_needs_realloc_nothrow_move() { return test_insert_needs_realloc<TestType>(); }
int test_insert_needs_realloc_throwing_move() { return test_insert_needs_realloc<TestThrowingMoveType>(); }

}  // namespace

ADD_TEST_CASE("", "dynarray", test_insert_empty);
ADD_TEST_CASE("", "dynarray", test_insert_no_realloc);
ADD_TEST_CASE("", "dynarray", test_insert_needs_realloc_nothrow_move);
ADD_TEST_CASE("", "dynarray", test_insert_needs_realloc_throwing_move);

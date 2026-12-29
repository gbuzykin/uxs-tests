#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_erase_from_empty() {
    TestAllocator<void> al;

    {
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        VERIFY(v.erase(v.begin(), v.end()) == v.end());
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(Ty::instance_count == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_erase_one() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst1 = {1, 2, 3, 4};
        std::initializer_list<int> tst2 = {1, 3, 4};
        std::initializer_list<int> tst3 = {3, 4};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        // back
        auto it = v.erase(v.end() - 1);
        VERIFY(it == v.end());
        CHECK(v, tst1);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 9);
        VERIFY(al.get_alloc_detected() == 0);
        // mid
        it = v.erase(v.begin() + 1);
        VERIFY(it == v.begin() + 1);
        CHECK(v, tst2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 8);
        VERIFY(al.get_alloc_detected() == 0);
        // front
        it = v.erase(v.begin());
        VERIFY(it == v.begin());
        CHECK(v, tst3);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 7);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_erase_multi() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        std::initializer_list<int> tst1 = {1, 2, 3, 4, 5, 6, 7};
        std::initializer_list<int> tst2 = {1, 2, 3, 6, 7};
        std::initializer_list<int> tst3 = {3, 6, 7};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        al.reset_alloc_detected();
        // back
        auto it = v.erase(v.end() - 2, v.end());
        VERIFY(it == v.end());
        CHECK(v, tst1);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 16);
        VERIFY(al.get_alloc_detected() == 0);
        // mid
        it = v.erase(v.begin() + 3, v.begin() + 5);
        VERIFY(it == v.begin() + 3);
        CHECK(v, tst2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 14);
        VERIFY(al.get_alloc_detected() == 0);
        // front
        it = v.erase(v.begin(), v.begin() + 2);
        VERIFY(it == v.begin());
        CHECK(v, tst3);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_detected() == 0);
        // no erase
        it = v.erase(v.end(), v.end());
        VERIFY(it == v.end());
        CHECK(v, tst3);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_detected() == 0);
        it = v.erase(v.begin() + 1, v.begin() + 1);
        VERIFY(it == v.begin() + 1);
        CHECK(v, tst3);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_detected() == 0);
        it = v.erase(v.begin(), v.begin());
        VERIFY(it == v.begin());
        CHECK(v, tst3);
        VERIFY(v.capacity() >= v.size());
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "dynarray", test_erase_from_empty);
ADD_TEST_CASE("", "dynarray", test_erase_one);
ADD_TEST_CASE("", "dynarray", test_erase_multi);

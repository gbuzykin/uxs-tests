#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>

#include <functional>
#include <initializer_list>
#include <iterator>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_erase_from_empty() {
    TestAllocator<void> al;

    {
        uxs::multiset<TestType, std::less<TestType>, TestAllocator<TestType>> ms(al);
        auto it = ms.erase(ms.begin(), ms.end());
        VERIFY(it == ms.end());
        CHECK_EMPTY(ms);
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
        uxs::multiset<TestType, std::less<TestType>, TestAllocator<TestType>> ms(init, al);
        // back
        auto it = ms.erase(std::prev(ms.end()));
        VERIFY(it == ms.end());
        CHECK(ms, tst1);
        VERIFY(Ty::instance_count == 9);
        VERIFY(al.get_alloc_count() == 4);
        // mid
        it = ms.erase(std::next(ms.begin()));
        VERIFY(it == std::next(ms.begin()));
        CHECK(ms, tst2);
        VERIFY(Ty::instance_count == 8);
        VERIFY(al.get_alloc_count() == 3);
        // front
        it = ms.erase(ms.begin());
        VERIFY(it == ms.begin());
        CHECK(ms, tst3);
        VERIFY(Ty::instance_count == 7);
        VERIFY(al.get_alloc_count() == 2);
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
        uxs::multiset<TestType, std::less<TestType>, TestAllocator<TestType>> ms(init, al);
        // back
        auto it = ms.erase(std::prev(ms.end(), 2), ms.end());
        VERIFY(it == ms.end());
        CHECK(ms, tst1);
        VERIFY(Ty::instance_count == 16);
        VERIFY(al.get_alloc_count() == 7);
        // mid
        it = ms.erase(std::next(ms.begin(), 3), std::next(ms.begin(), 5));
        VERIFY(it == std::next(ms.begin(), 3));
        CHECK(ms, tst2);
        VERIFY(Ty::instance_count == 14);
        VERIFY(al.get_alloc_count() == 5);
        // front
        it = ms.erase(ms.begin(), std::next(ms.begin(), 2));
        VERIFY(it == ms.begin());
        CHECK(ms, tst3);
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_count() == 3);
        // no erase
        it = ms.erase(ms.end(), ms.end());
        VERIFY(it == ms.end());
        CHECK(ms, tst3);
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_count() == 3);
        it = ms.erase(std::next(ms.begin()), std::next(ms.begin()));
        VERIFY(it == std::next(ms.begin()));
        CHECK(ms, tst3);
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_count() == 3);
        it = ms.erase(ms.begin(), ms.begin());
        VERIFY(it == ms.begin());
        CHECK(ms, tst3);
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_count() == 3);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "multiset", test_erase_from_empty);
ADD_TEST_CASE("", "multiset", test_erase_one);
ADD_TEST_CASE("", "multiset", test_erase_multi);

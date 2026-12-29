#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>

#include <functional>
#include <initializer_list>
#include <iterator>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_emplace_to_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {10};
        uxs::multiset<TestType, std::less<TestType>, TestAllocator<TestType>> ms(al);
        auto it = ms.emplace(10);
        VERIFY(it == ms.begin());
        CHECK(ms, tst);
        VERIFY(Ty::instance_count == 1);
        VERIFY(Ty::not_empty_count == 1);
        VERIFY(al.get_alloc_detected() == 1);
        VERIFY(al.get_alloc_count() == 1);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_emplace() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {2, 3, 4, 6, 7};
        std::initializer_list<int> tst1 = {2, 3, 4, 6, 7, 8};
        std::initializer_list<int> tst2 = {2, 3, 4, 5, 6, 7, 8};
        std::initializer_list<int> tst3 = {1, 2, 3, 4, 5, 6, 7, 8};
        uxs::multiset<TestType, std::less<TestType>, TestAllocator<TestType>> ms(init, al);
        // back
        auto it = ms.emplace(8);
        VERIFY(it == std::prev(ms.end()));
        CHECK(ms, tst1);
        VERIFY(Ty::instance_count == 11);
        VERIFY(al.get_alloc_detected() == 6);
        VERIFY(al.get_alloc_count() == 6);
        // mid
        it = ms.emplace(5);
        VERIFY(it == std::next(ms.begin(), 3));
        CHECK(ms, tst2);
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 7);
        // front
        it = ms.emplace(1);
        VERIFY(it == ms.begin());
        CHECK(ms, tst3);
        VERIFY(Ty::instance_count == 13);
        VERIFY(al.get_alloc_detected() == 8);
        VERIFY(al.get_alloc_count() == 8);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "multiset", test_emplace_to_empty);
ADD_TEST_CASE("", "multiset", test_emplace);

#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/set.h>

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
        uxs::set<TestType, std::less<TestType>, TestAllocator<TestType>> s(al);
        auto result = s.emplace(10);
        VERIFY(result.second && result.first == s.begin());
        CHECK(s, tst);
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
        uxs::set<TestType, std::less<TestType>, TestAllocator<TestType>> s(init, al);
        // back
        auto result = s.emplace(8);
        VERIFY(result.second && result.first == std::prev(s.end()));
        CHECK(s, tst1);
        VERIFY(Ty::instance_count == 11);
        VERIFY(al.get_alloc_detected() == 6);
        VERIFY(al.get_alloc_count() == 6);
        // mid
        result = s.emplace(5);
        VERIFY(result.second && result.first == std::next(s.begin(), 3));
        CHECK(s, tst2);
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 7);
        // front
        result = s.emplace(1);
        VERIFY(result.second && result.first == s.begin());
        CHECK(s, tst3);
        VERIFY(Ty::instance_count == 13);
        VERIFY(al.get_alloc_detected() == 8);
        VERIFY(al.get_alloc_count() == 8);
        // existing
        result = s.emplace(1);
        VERIFY(!result.second && result.first == s.begin());
        CHECK(s, tst3);
        VERIFY(Ty::instance_count == 13);
        VERIFY(al.get_alloc_detected() == 9);
        VERIFY(al.get_alloc_count() == 8);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "set", test_emplace_to_empty);
ADD_TEST_CASE("", "set", test_emplace);

#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/set.h>

#include <functional>
#include <initializer_list>
#include <vector>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType, typename Src = std::vector<TestType>>
int test_range_empty_to_empty() {
    TestAllocator<void> al;

    {
        Src src;
        uxs::set<Ty, std::less<Ty>, TestAllocator<Ty>> s(al);
        s.assign(src.begin(), src.end());
        CHECK_EMPTY(s);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType, typename Src = std::vector<TestType>>
int test_range_not_empty_to_empty() {
    TestAllocator<void> al;

    {
        Src src = {1, 2, 3, 3, 3, 4, 4, 5};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5};
        uxs::set<Ty, std::less<Ty>, TestAllocator<Ty>> s(al);
        s.assign(src.begin(), src.end());
        CHECK(s, tst);
        VERIFY(Ty::instance_count == 13);
        VERIFY(Ty::not_empty_count == 13);
        VERIFY(al.get_alloc_detected() == 8);
        VERIFY(al.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType, typename Src = std::vector<TestType>>
int test_range_more() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src = {11, 12, 12, 13, 14, 14, 14, 15, 15, 16, 16, 17};
        std::initializer_list<int> tst = {11, 12, 13, 14, 15, 16, 17};
        uxs::set<Ty, std::less<Ty>, TestAllocator<Ty>> s(init, al);
        s.assign(src.begin(), src.end());
        CHECK(s, tst);
        VERIFY(Ty::instance_count == 24);
        VERIFY(Ty::not_empty_count == 24);
        VERIFY(al.get_alloc_detected() == 9);
        VERIFY(al.get_alloc_count() == 7);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType, typename Src = std::vector<TestType>>
int test_range_less() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        Src src = {11, 12, 12, 13, 14, 14, 14, 15};
        std::initializer_list<int> tst = {11, 12, 13, 14, 15};
        uxs::set<Ty, std::less<Ty>, TestAllocator<Ty>> s(init, al);
        s.assign(src.begin(), src.end());
        CHECK(s, tst);
        VERIFY(Ty::instance_count == 20);
        VERIFY(Ty::not_empty_count == 20);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType, typename Src = std::vector<TestType>>
int test_range_same_amount() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src = {11, 11, 12, 12, 13, 14, 15, 15, 15};
        std::initializer_list<int> tst = {11, 12, 13, 14, 15};
        uxs::set<Ty, std::less<Ty>, TestAllocator<Ty>> s(init, al);
        s.assign(src.begin(), src.end());
        CHECK(s, tst);
        VERIFY(Ty::instance_count == 19);
        VERIFY(Ty::not_empty_count == 19);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType, typename Src = std::vector<TestType>>
int test_range_empty_to_not_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        Src src;
        uxs::set<Ty, std::less<Ty>, TestAllocator<Ty>> s(init, al);
        s.assign(src.begin(), src.end());
        CHECK_EMPTY(s);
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

ADD_TEST_CASE("", "set", test_range_empty_to_empty);
ADD_TEST_CASE("", "set", test_range_not_empty_to_empty);
ADD_TEST_CASE("", "set", test_range_more);
ADD_TEST_CASE("", "set", test_range_less);
ADD_TEST_CASE("", "set", test_range_same_amount);
ADD_TEST_CASE("", "set", test_range_empty_to_not_empty);

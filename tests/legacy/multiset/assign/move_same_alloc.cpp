#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>

#include <functional>
#include <initializer_list>

using namespace uxs_testsuite;

// NOLINTBEGIN(bugprone-use-after-move)
namespace {

template<typename Ty = TestType>
int test_move_empty_to_empty() {
    TestAllocator<void> al;

    {
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(al);
        ms = std::move(ms_from);
        CHECK_EMPTY(ms);
        VERIFY(ms.get_allocator() == al);
        CHECK_EMPTY(ms_from);
        VERIFY(ms_from.get_allocator() == al);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_not_empty_to_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(init, al);
        ms = std::move(ms_from);
        CHECK(ms, init);
        VERIFY(ms.get_allocator() == al);
        CHECK_EMPTY(ms_from);
        VERIFY(ms_from.get_allocator() == al);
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
int test_move_not_empty_to_not_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15, 16, 17};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(init, al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(init2, al);
        ms = std::move(ms_from);
        CHECK(ms, init2);
        VERIFY(ms.get_allocator() == al);
        CHECK_EMPTY(ms_from);
        VERIFY(ms_from.get_allocator() == al);
        VERIFY(Ty::instance_count == 19);
        VERIFY(Ty::not_empty_count == 19);
        VERIFY(al.get_alloc_detected() == 12);
        VERIFY(al.get_alloc_count() == 7);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_empty_to_not_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(init, al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(al);
        ms = std::move(ms_from);
        CHECK_EMPTY(ms);
        VERIFY(ms.get_allocator() == al);
        CHECK_EMPTY(ms_from);
        VERIFY(ms_from.get_allocator() == al);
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
// NOLINTEND(bugprone-use-after-move)

ADD_TEST_CASE("", "multiset", test_move_empty_to_empty);
ADD_TEST_CASE("", "multiset", test_move_not_empty_to_empty);
ADD_TEST_CASE("", "multiset", test_move_not_empty_to_not_empty);
ADD_TEST_CASE("", "multiset", test_move_empty_to_not_empty);

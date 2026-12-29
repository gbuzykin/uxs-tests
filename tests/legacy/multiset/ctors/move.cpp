#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>

#include <functional>
#include <initializer_list>

using namespace uxs_testsuite;

// NOLINTBEGIN(bugprone-use-after-move)
namespace {

template<typename Ty = TestType>
int test_move_from_empty_move_alloc() {
    TestAllocator<void> al;

    {
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(std::move(ms_from));
        CHECK_EMPTY(ms);
        VERIFY(ms.get_allocator() == al);
        CHECK_EMPTY(ms_from);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_detected() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_from_empty_new_alloc() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(al2);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(std::move(ms_from), al);
        CHECK_EMPTY(ms);
        VERIFY(ms.get_allocator() == al);
        CHECK_EMPTY(ms_from);
        VERIFY(ms_from.get_allocator() == al2);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
        VERIFY(al2.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_detected() == 0);
    VERIFY(al2.get_alloc_detected() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_from_empty_same_alloc() {
    TestAllocator<void> al;

    {
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(std::move(ms_from), al);
        CHECK_EMPTY(ms);
        VERIFY(ms.get_allocator() == al);
        CHECK_EMPTY(ms_from);
        VERIFY(ms_from.get_allocator() == al);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_detected() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_from_not_empty_move_alloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(init, al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(std::move(ms_from));
        CHECK(ms, init);
        VERIFY(ms.get_allocator() == al);
        CHECK_EMPTY(ms_from);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_from_not_empty_new_alloc() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {  // different allocators -> per-element movement
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(init, al2);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(std::move(ms_from), al);
        CHECK(ms, init);
        VERIFY(ms.get_allocator() == al);
        VERIFY(ms_from.size() == 0);
        VERIFY(ms_from.get_allocator() == al2);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al2.get_alloc_detected() == 5);
        VERIFY(al2.get_alloc_count() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_from_not_empty_same_alloc() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(init, al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(std::move(ms_from), al);
        CHECK(ms, init);
        VERIFY(ms.get_allocator() == al);
        CHECK_EMPTY(ms_from);
        VERIFY(ms_from.get_allocator() == al);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace
// NOLINTEND(bugprone-use-after-move)

ADD_TEST_CASE("", "multiset", test_move_from_empty_move_alloc);
ADD_TEST_CASE("", "multiset", test_move_from_empty_new_alloc);
ADD_TEST_CASE("", "multiset", test_move_from_empty_same_alloc);
ADD_TEST_CASE("", "multiset", test_move_from_not_empty_move_alloc);
ADD_TEST_CASE("", "multiset", test_move_from_not_empty_new_alloc);
ADD_TEST_CASE("", "multiset", test_move_from_not_empty_same_alloc);

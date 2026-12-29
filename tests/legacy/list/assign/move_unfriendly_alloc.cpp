#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

// NOLINTBEGIN(bugprone-use-after-move)
namespace {

template<typename Ty = TestType>
int test_move_empty_to_empty() {
    UnfriendlyTestAllocator<void> al;
    UnfriendlyTestAllocator<void> al2;

    {
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l(al);
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l_from(al2);
        l = std::move(l_from);
        CHECK_EMPTY(l);
        VERIFY(l.get_allocator() == al);
        VERIFY(l_from.get_allocator() == al2);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
        VERIFY(al2.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_not_empty_to_empty() {
    UnfriendlyTestAllocator<void> al;
    UnfriendlyTestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l(al);
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l_from(init, al2);
        l = std::move(l_from);
        CHECK(l, init);
        VERIFY(l.get_allocator() == al);
        VERIFY(l_from.get_allocator() == al2);
        VERIFY(Ty::instance_count == 15);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 5);
        VERIFY(al2.get_alloc_detected() == 5);
        VERIFY(al2.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_more() {
    UnfriendlyTestAllocator<void> al;
    UnfriendlyTestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15, 16, 17};
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l(init, al);
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l_from(init2, al2);
        l = std::move(l_from);
        CHECK(l, init2);
        VERIFY(l.get_allocator() == al);
        VERIFY(l_from.get_allocator() == al2);
        VERIFY(Ty::instance_count == 26);
        VERIFY(Ty::not_empty_count == 19);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 7);
        VERIFY(al2.get_alloc_detected() == 7);
        VERIFY(al2.get_alloc_count() == 7);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_less() {
    UnfriendlyTestAllocator<void> al;
    UnfriendlyTestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15};
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l(init, al);
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l_from(init2, al2);
        l = std::move(l_from);
        CHECK(l, init2);
        VERIFY(l.get_allocator() == al);
        VERIFY(l_from.get_allocator() == al2);
        VERIFY(Ty::instance_count == 22);
        VERIFY(Ty::not_empty_count == 17);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 5);
        VERIFY(al2.get_alloc_detected() == 5);
        VERIFY(al2.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_same_amount() {
    UnfriendlyTestAllocator<void> al;
    UnfriendlyTestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15};
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l(init, al);
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l_from(init2, al2);
        l = std::move(l_from);
        CHECK(l, init2);
        VERIFY(l.get_allocator() == al);
        VERIFY(l_from.get_allocator() == al2);
        VERIFY(Ty::instance_count == 20);
        VERIFY(Ty::not_empty_count == 15);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 5);
        VERIFY(al2.get_alloc_detected() == 5);
        VERIFY(al2.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_empty_to_not_empty() {
    UnfriendlyTestAllocator<void> al;
    UnfriendlyTestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l(init, al);
        uxs::list<Ty, UnfriendlyTestAllocator<Ty>> l_from(al2);
        l = std::move(l_from);
        CHECK_EMPTY(l);
        VERIFY(l.get_allocator() == al);
        VERIFY(l_from.get_allocator() == al2);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al.get_alloc_count() == 0);
        VERIFY(al2.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

}  // namespace
// NOLINTEND(bugprone-use-after-move)

ADD_TEST_CASE("", "list", test_move_empty_to_empty);
ADD_TEST_CASE("", "list", test_move_not_empty_to_empty);
ADD_TEST_CASE("", "list", test_move_more);
ADD_TEST_CASE("", "list", test_move_less);
ADD_TEST_CASE("", "list", test_move_same_amount);
ADD_TEST_CASE("", "list", test_move_empty_to_not_empty);

#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

// NOLINTBEGIN(bugprone-use-after-move)
namespace {

template<typename Ty = TestType>
int test_move_empty_to_empty() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v_from(al2);
        v = std::move(v_from);
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(v.get_allocator() == al2);
        CHECK_EMPTY(v_from);
        VERIFY(v_from.capacity() == 0);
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
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v_from(init, al2);
        v = std::move(v_from);
        CHECK(v, init);
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al2);
        CHECK_EMPTY(v_from);
        VERIFY(v_from.capacity() == 0);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 0);
        VERIFY(al2.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_not_empty_to_not_empty() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15, 16, 17};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v_from(init2, al2);
        al.reset_alloc_detected();
        v = std::move(v_from);
        CHECK(v, init2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al2);
        CHECK_EMPTY(v_from);
        VERIFY(v_from.capacity() == 0);
        VERIFY(Ty::instance_count == 19);
        VERIFY(Ty::not_empty_count == 19);
        VERIFY(al.get_alloc_detected() == 0);
        VERIFY(al2.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_move_empty_to_not_empty() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v_from(al2);
        al.reset_alloc_detected();
        v = std::move(v_from);
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(v.get_allocator() == al2);
        CHECK_EMPTY(v_from);
        VERIFY(v_from.capacity() == 0);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == 0);
        VERIFY(al2.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

}  // namespace
// NOLINTEND(bugprone-use-after-move)

ADD_TEST_CASE("", "dynarray", test_move_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_move_not_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_move_not_empty_to_not_empty);
ADD_TEST_CASE("", "dynarray", test_move_empty_to_not_empty);

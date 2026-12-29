#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_copy_empty_to_empty() {
    UnfriendlyTestAllocator<void> al;
    UnfriendlyTestAllocator<void> al2;

    {
        uxs::dynarray<Ty, 0, UnfriendlyTestAllocator<Ty>> v(al);
        uxs::dynarray<Ty, 0, UnfriendlyTestAllocator<Ty>> v_from(al2);
        v = v_from;
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(v.get_allocator() == al2);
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
int test_copy_not_empty_to_empty() {
    UnfriendlyTestAllocator<void> al;
    UnfriendlyTestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, UnfriendlyTestAllocator<Ty>> v(al);
        uxs::dynarray<Ty, 0, UnfriendlyTestAllocator<Ty>> v_from(init, al2);
        v = v_from;
        CHECK(v, init);
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al2);
        VERIFY(Ty::instance_count == 15);
        VERIFY(Ty::not_empty_count == 15);
        VERIFY(al.get_alloc_detected() == 0);
        VERIFY(al2.get_alloc_detected() == v_from.capacity() + v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_copy_not_empty_to_not_empty() {
    UnfriendlyTestAllocator<void> al;
    UnfriendlyTestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15, 16, 17};
        uxs::dynarray<Ty, 0, UnfriendlyTestAllocator<Ty>> v(init, al);
        uxs::dynarray<Ty, 0, UnfriendlyTestAllocator<Ty>> v_from(init2, al2);
        al.reset_alloc_detected();
        v = v_from;
        CHECK(v, init2);
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al2);
        VERIFY(Ty::instance_count == 26);
        VERIFY(Ty::not_empty_count == 26);
        VERIFY(al.get_alloc_detected() == 0);
        VERIFY(al2.get_alloc_detected() == v_from.capacity() + v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_copy_empty_to_not_empty() {
    UnfriendlyTestAllocator<void> al;
    UnfriendlyTestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, UnfriendlyTestAllocator<Ty>> v(init, al);
        uxs::dynarray<Ty, 0, UnfriendlyTestAllocator<Ty>> v_from(al2);
        al.reset_alloc_detected();
        v = v_from;
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(v.get_allocator() == al2);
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

ADD_TEST_CASE("", "dynarray", test_copy_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_copy_not_empty_to_empty);
ADD_TEST_CASE("", "dynarray", test_copy_not_empty_to_not_empty);
ADD_TEST_CASE("", "dynarray", test_copy_empty_to_not_empty);

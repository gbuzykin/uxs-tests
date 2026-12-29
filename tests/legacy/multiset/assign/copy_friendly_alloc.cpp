#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>

#include <functional>
#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_copy_empty_to_empty() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(al2);
        ms = ms_from;
        CHECK_EMPTY(ms);
        VERIFY(ms.get_allocator() == al);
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
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(init, al2);
        ms = ms_from;
        CHECK(ms, init);
        VERIFY(ms.get_allocator() == al);
        VERIFY(Ty::instance_count == 15);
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
int test_copy_more() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15, 16, 17};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(init, al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(init2, al2);
        ms = ms_from;
        CHECK(ms, init2);
        VERIFY(ms.get_allocator() == al);
        VERIFY(Ty::instance_count == 26);
        VERIFY(Ty::not_empty_count == 26);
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
int test_copy_less() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5, 6, 7};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(init, al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(init2, al2);
        ms = ms_from;
        CHECK(ms, init2);
        VERIFY(ms.get_allocator() == al);
        VERIFY(Ty::instance_count == 22);
        VERIFY(Ty::not_empty_count == 22);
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
int test_copy_same_amount() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<Ty> init2 = {11, 12, 13, 14, 15};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(init, al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(init2, al2);
        ms = ms_from;
        CHECK(ms, init2);
        VERIFY(ms.get_allocator() == al);
        VERIFY(Ty::instance_count == 20);
        VERIFY(Ty::not_empty_count == 20);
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
int test_copy_empty_to_not_empty() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(init, al);
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(al2);
        ms = ms_from;
        CHECK_EMPTY(ms);
        VERIFY(ms.get_allocator() == al);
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

ADD_TEST_CASE("", "multiset", test_copy_empty_to_empty);
ADD_TEST_CASE("", "multiset", test_copy_not_empty_to_empty);
ADD_TEST_CASE("", "multiset", test_copy_more);
ADD_TEST_CASE("", "multiset", test_copy_less);
ADD_TEST_CASE("", "multiset", test_copy_same_amount);
ADD_TEST_CASE("", "multiset", test_copy_empty_to_not_empty);

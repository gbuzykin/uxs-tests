#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_value_empty() {
    TestAllocator<void> al;

    {
        uxs::dynarray<TestType, 0, TestAllocator<TestType>> v(0, 10, al);
        CHECK_EMPTY(v);
        VERIFY(v.capacity() == 0);
        VERIFY(v.get_allocator() == al);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_detected() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_value_not_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {10, 10, 10, 10, 10};
        uxs::dynarray<TestType, 0, TestAllocator<TestType>> v(5, 10, al);
        CHECK(v, tst);
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al);
        VERIFY(Ty::instance_count == 5);
        VERIFY(Ty::not_empty_count == 5);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "dynarray", test_value_empty);
ADD_TEST_CASE("", "dynarray", test_value_not_empty);

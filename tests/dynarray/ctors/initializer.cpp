#include "uxs_tests/dynarray_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_initializer_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init;
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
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
int test_initializer_not_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init, al);
        CHECK(v, init);
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "dynarray", test_initializer_empty);
ADD_TEST_CASE("", "dynarray", test_initializer_not_empty);

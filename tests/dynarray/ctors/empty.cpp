#include "uxs_tests/dynarray_tests.h"

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_empty_default_alloc() {
    uxs::dynarray<Ty, 0> v;
    CHECK_EMPTY(v);
    VERIFY(v.capacity() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_empty_external_alloc() {
    TestAllocator<void> al;

    {
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(al);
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

}  // namespace

ADD_TEST_CASE("", "dynarray", test_empty_default_alloc);
ADD_TEST_CASE("", "dynarray", test_empty_external_alloc);

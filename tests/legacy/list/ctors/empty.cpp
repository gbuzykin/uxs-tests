#include "uxs_tests/legacy/list_tests.h"

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_empty_default_alloc() {
    uxs::list<Ty> l;
    CHECK_EMPTY(l);
    return 0;
}

template<typename Ty = TestType>
int test_empty_external_alloc() {
    TestAllocator<void> al;

    {
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        CHECK_EMPTY(l);
        VERIFY(l.get_allocator() == al);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_detected() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_empty_default_alloc);
ADD_TEST_CASE("", "list", test_empty_external_alloc);

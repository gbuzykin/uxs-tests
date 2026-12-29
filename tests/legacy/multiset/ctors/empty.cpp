#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>

#include <functional>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_empty_default_alloc() {
    uxs::multiset<Ty> ms;
    CHECK_EMPTY(ms);
    return 0;
}

template<typename Ty = TestType>
int test_empty_external_alloc() {
    TestAllocator<void> al;

    {
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(al);
        CHECK_EMPTY(ms);
        VERIFY(ms.get_allocator() == al);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_detected() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "multiset", test_empty_default_alloc);
ADD_TEST_CASE("", "multiset", test_empty_external_alloc);

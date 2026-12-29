#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>

#include <functional>
#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_initializer_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init;
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(init, al);
        CHECK_EMPTY(ms);
        VERIFY(ms.get_allocator() == al);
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
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(init, al);
        CHECK(ms, init);
        VERIFY(ms.get_allocator() == al);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY(al.get_alloc_detected() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "multiset", test_initializer_empty);
ADD_TEST_CASE("", "multiset", test_initializer_not_empty);

#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multiset.h>

#include <functional>
#include <vector>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType, typename Src = std::vector<Ty>>
int test_range_empty() {
    TestAllocator<void> al;

    {
        Src init;
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(init.begin(), init.end(), al);
        CHECK_EMPTY(ms);
        VERIFY(ms.get_allocator() == al);
        VERIFY(Ty::instance_count == 0);
        VERIFY(al.get_alloc_detected() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_detected() == 0);
    return 0;
}

template<typename Ty = TestType, typename Src = std::vector<Ty>>
int test_range_not_empty() {
    TestAllocator<void> al;

    {
        Src init = {1, 2, 3, 4, 5};
        uxs::multiset<Ty, std::less<Ty>, TestAllocator<Ty>> ms(init.begin(), init.end(), al);
        CHECK(ms, init);
        VERIFY(ms.get_allocator() == al);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 10 : 5));
        VERIFY(Ty::not_empty_count == (std::is_same<typename Src::value_type, Ty>::value ? 10 : 5));
        VERIFY(al.get_alloc_detected() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "multiset", test_range_empty);
ADD_TEST_CASE("", "multiset", test_range_not_empty);

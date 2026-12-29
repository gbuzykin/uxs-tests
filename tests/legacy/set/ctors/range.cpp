#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/set.h>

#include <functional>
#include <initializer_list>
#include <vector>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType, typename Src = std::vector<Ty>>
int test_range_empty() {
    TestAllocator<void> al;

    {
        Src init;
        uxs::set<Ty, std::less<Ty>, TestAllocator<Ty>> s(init.begin(), init.end(), al);
        CHECK_EMPTY(s);
        VERIFY(s.get_allocator() == al);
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
        Src init = {1, 2, 2, 2, 3, 3, 4, 5};
        std::initializer_list<int> tst = {1, 2, 3, 4, 5};
        uxs::set<Ty, std::less<Ty>, TestAllocator<Ty>> s(init.begin(), init.end(), al);
        CHECK(s, tst);
        VERIFY(s.get_allocator() == al);
        VERIFY(Ty::instance_count == (std::is_same<typename Src::value_type, Ty>::value ? 13 : 5));
        VERIFY(Ty::not_empty_count == (std::is_same<typename Src::value_type, Ty>::value ? 13 : 5));
        VERIFY(al.get_alloc_detected() == 8);
        VERIFY(al.get_alloc_count() == 5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "set", test_range_empty);
ADD_TEST_CASE("", "set", test_range_not_empty);

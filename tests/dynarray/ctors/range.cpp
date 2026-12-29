#include "uxs_tests/dynarray_tests.h"

#include <uxs/iterator.h>

#include <list>
#include <vector>

using namespace uxs_testsuite;

namespace {

template<typename Ty, typename Src>
int test_range_empty() {
    TestAllocator<void> al;

    {
        Src init;
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init.begin(), init.end(), al);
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

template<typename Ty, typename Src>
int test_range_not_empty() {
    TestAllocator<void> al;

    {
        Src init = {1, 2, 3, 4, 5};
        uxs::dynarray<Ty, 0, TestAllocator<Ty>> v(init.begin(), init.end(), al);
        CHECK(v, init);
        VERIFY(v.capacity() >= v.size());
        VERIFY(v.get_allocator() == al);
        VERIFY(Ty::instance_count == 10);
        VERIFY(Ty::not_empty_count == 10);
        VERIFY((est::is_random_access_iterator<typename Src::iterator>::value ? al.get_alloc_detected() :
                                                                                al.get_alloc_count()) == v.capacity());
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

int test_range_empty_random_access_range() { return test_range_empty<TestType, std::vector<TestType>>(); }
int test_range_not_empty_random_access_range() { return test_range_not_empty<TestType, std::vector<TestType>>(); }
int test_range_empty_generic_input_range() { return test_range_empty<TestType, std::list<TestType>>(); }
int test_range_not_empty_generic_input_range() { return test_range_not_empty<TestType, std::list<TestType>>(); }

}  // namespace

ADD_TEST_CASE("", "dynarray", test_range_empty_random_access_range);
ADD_TEST_CASE("", "dynarray", test_range_not_empty_random_access_range);
ADD_TEST_CASE("", "dynarray", test_range_empty_generic_input_range);
ADD_TEST_CASE("", "dynarray", test_range_not_empty_generic_input_range);

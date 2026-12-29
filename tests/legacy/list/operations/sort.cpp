#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_sort() {
    TestAllocator<void> al;

    {
        uxs::list<Ty, TestAllocator<Ty>> l{{5, 9, 0, 1, 3}, al};
        std::initializer_list<int> tst = {0, 1, 3, 5, 9};
        l.sort();
        CHECK(l, tst);
    }

    {
        uxs::list<Ty, TestAllocator<Ty>> l{{8, 7, 2, 6, 4}, al};
        std::initializer_list<int> tst = {2, 4, 6, 7, 8};
        l.sort();
        CHECK(l, tst);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_sort);

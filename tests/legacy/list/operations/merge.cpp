#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_merge() {
    TestAllocator<void> al;

    {
        uxs::list<Ty, TestAllocator<Ty>> l1{{0, 1, 3, 5, 9}, al};
        uxs::list<Ty, TestAllocator<Ty>> l2{{2, 4, 6, 7, 8}, al};
        std::initializer_list<int> tst = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
        l1.merge(l2);
        CHECK(l1, tst);
        CHECK_EMPTY(l2);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_merge);

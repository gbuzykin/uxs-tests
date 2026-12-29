#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_unique() {
    TestAllocator<void> al;

    {
        uxs::list<Ty, TestAllocator<Ty>> list4{{0, 1, 2, 2, 2, 5, 6, 7, 3, 3}, al};
        list4.unique();
        std::initializer_list<Ty> tst6 = {0, 1, 2, 5, 6, 7, 3};
        CHECK(list4, tst6);
        return 0;
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_unique);

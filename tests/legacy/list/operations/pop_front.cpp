#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_pop_front() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst = {2, 3, 4, 5};
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        l.pop_front();
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 9);
        VERIFY(al.get_alloc_count() == 4);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_pop_front);

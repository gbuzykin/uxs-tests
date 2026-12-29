#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_remove() {
    TestAllocator<void> al;

    {
        uxs::list<Ty, TestAllocator<Ty>> list3{{0, 1, 2, 3, 4, 5, 6, 7, 3, 2}, al};
        list3.remove(2);
        std::initializer_list<Ty> tst4 = {0, 1, 3, 4, 5, 6, 7, 3};
        CHECK(list3, tst4);
        list3.remove_if([](decltype(*list3.begin()) el) { return el == 3; });
        std::initializer_list<Ty> tst5 = {0, 1, 4, 5, 6, 7};
        CHECK(list3, tst5);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_remove);

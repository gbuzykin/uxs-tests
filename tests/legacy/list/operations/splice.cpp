#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_splice() {
    TestAllocator<void> al;

    {
        uxs::list<Ty, TestAllocator<Ty>> l1{{1, 2, 3, 4, 5}, al};
        uxs::list<Ty, TestAllocator<Ty>> l2{{10, 20, 30, 40, 50}, al};

        auto it = l1.begin();
        std::advance(it, 2);

        std::initializer_list<int> tst1 = {1, 2, 10, 20, 30, 40, 50, 3, 4, 5};
        l1.splice(it, l2);
        CHECK(l1, tst1);
        VERIFY(l2.size() == 0);
        VERIFY(l2.begin() == l2.end());

        std::initializer_list<int> tst2 = {1, 2, 10, 20, 30, 40, 50};
        std::initializer_list<int> tst3 = {3, 4, 5};
        l2.splice(l2.begin(), l1, it, l1.end());
        CHECK(l1, tst2);
        CHECK(l2, tst3);

        std::initializer_list<int> tst4 = {1, 2, 5, 10, 20, 30, 40, 50};
        std::initializer_list<int> tst5 = {3, 4};
        l1.splice(std::next(l1.begin(), 2), l2, std::next(l2.begin(), 2));
        CHECK(l1, tst4);
        CHECK(l2, tst5);

        std::initializer_list<int> tst6 = {1, 2, 20, 5, 10, 30, 40, 50};
        l1.splice(std::next(l1.begin(), 2), l1, std::next(l1.begin(), 4));
        CHECK(l1, tst6);

        std::initializer_list<int> tst7 = {1, 2, 5, 10, 30, 40, 50, 20};
        l1.splice(std::next(l1.begin(), 2), l1, std::next(l1.begin(), 3), l1.end());
        CHECK(l1, tst7);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_splice);

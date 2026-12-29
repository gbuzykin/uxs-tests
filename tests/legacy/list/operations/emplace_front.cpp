#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_emplace_front_to_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {10};
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        auto* p = &l.emplace_front(10);
        VERIFY(p == &l.front());
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 1);
        VERIFY(al.get_alloc_detected() == 1);
        VERIFY(al.get_alloc_count() == 1);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_emplace_front() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst = {6, 1, 2, 3, 4, 5};
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        auto* p = &l.emplace_front(6);
        VERIFY(p == &l.front());
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 11);
        VERIFY(al.get_alloc_detected() == 6);
        VERIFY(al.get_alloc_count() == 6);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_emplace_front_to_empty);
ADD_TEST_CASE("", "list", test_emplace_front);

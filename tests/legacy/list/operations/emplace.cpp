#include "uxs_tests/legacy/list_tests.h"

#include <initializer_list>

using namespace uxs_testsuite;

namespace {

template<typename Ty = TestType>
int test_emplace_to_empty() {
    TestAllocator<void> al;

    {
        std::initializer_list<int> tst = {10};
        uxs::list<Ty, TestAllocator<Ty>> l(al);
        auto it = l.emplace(l.end(), 10);
        VERIFY(it == l.begin());
        CHECK(l, tst);
        VERIFY(Ty::instance_count == 1);
        VERIFY(Ty::not_empty_count == 1);
        VERIFY(al.get_alloc_detected() == 1);
        VERIFY(al.get_alloc_count() == 1);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

template<typename Ty = TestType>
int test_emplace() {
    TestAllocator<void> al;

    {
        std::initializer_list<Ty> init = {1, 2, 3, 4, 5};
        std::initializer_list<int> tst1 = {1, 2, 3, 4, 5, 6};
        std::initializer_list<int> tst2 = {1, 2, 3, 7, 4, 5, 6};
        std::initializer_list<int> tst3 = {8, 1, 2, 3, 7, 4, 5, 6};
        uxs::list<Ty, TestAllocator<Ty>> l(init, al);
        // back
        auto it = l.emplace(l.end(), 6);
        VERIFY(it == std::prev(l.end()));
        CHECK(l, tst1);
        VERIFY(Ty::instance_count == 11);
        VERIFY(al.get_alloc_detected() == 6);
        VERIFY(al.get_alloc_count() == 6);
        // mid
        it = l.emplace(std::next(l.begin(), 3), 7);
        VERIFY(it == std::next(l.begin(), 3));
        CHECK(l, tst2);
        VERIFY(Ty::instance_count == 12);
        VERIFY(al.get_alloc_detected() == 7);
        VERIFY(al.get_alloc_count() == 7);
        // front
        it = l.emplace(l.begin(), 8);
        VERIFY(it == l.begin());
        CHECK(l, tst3);
        VERIFY(Ty::instance_count == 13);
        VERIFY(al.get_alloc_detected() == 8);
        VERIFY(al.get_alloc_count() == 8);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    return 0;
}

}  // namespace

ADD_TEST_CASE("", "list", test_emplace_to_empty);
ADD_TEST_CASE("", "list", test_emplace);

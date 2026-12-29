#include "uxs_tests/legacy/rbtree_tests.h"

#include <uxs-legacy/multimap.h>

#include <functional>
#include <initializer_list>

using namespace uxs_testsuite;

// NOLINTBEGIN(bugprone-use-after-move)
namespace {

template<typename Ty = TestType>
int test_move_from_not_empty_new_alloc() {
    TestAllocator<void> al;
    TestAllocator<void> al2;

    {  // different allocators -> per-element movement
        std::initializer_list<std::pair<const Ty, Ty>> init = {{1, 10}, {2, 10}, {3, 10}, {4, 10}, {5, 10}};
        uxs::multimap<Ty, Ty, std::less<Ty>, TestAllocator<Ty>> ms_from(init, al2);
        uxs::multimap<Ty, Ty, std::less<Ty>, TestAllocator<Ty>> ms(std::move(ms_from), al);
        CHECK(ms, init);
        VERIFY(ms.get_allocator() == al);
        VERIFY(ms_from.size() == 0);
        VERIFY(ms_from.get_allocator() == al2);
        VERIFY(Ty::instance_count == 20);
        VERIFY(Ty::not_empty_count == 20);
        VERIFY(al.get_alloc_detected() == 5);
        VERIFY(al2.get_alloc_detected() == 5);
        VERIFY(al2.get_alloc_count() == 0);
    }

    VERIFY(Ty::instance_count == 0);
    VERIFY(al.get_alloc_count() == 0);
    VERIFY(al2.get_alloc_count() == 0);
    return 0;
}

}  // namespace
// NOLINTEND(bugprone-use-after-move)

ADD_TEST_CASE("", "multimap", test_move_from_not_empty_new_alloc);

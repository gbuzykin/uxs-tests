#include "uxs_testsuite/suite.h"

#include <uxs-legacy/pool_allocator.h>
#include <uxs/dllist.h>

#include <exception>

#define STR_(s) #s
#define STR(s)  STR_(s)

namespace {

bool dump_and_destroy_global_pool() {
    bool result = true;
    const auto* desc0 = uxs::detail::g_global_pool.desc();
    const auto* desc = desc0;
    do {
        std::size_t free_count = 0;
        auto* node = desc->free.next;
        while (node != &desc->free) {
            ++free_count;
            node = node->next;
        }

        if (!uxs::dllist_is_empty(&desc->partitions)) {
            const std::size_t node_count_per_partition = desc->node_count_per_partition;
            std::size_t partition_count = 0;
            std::size_t total_use_count = 0;
            node = desc->partitions.next;
            do {
                ++partition_count;
                total_use_count += static_cast<uxs::detail::pool_part_hdr_t*>(node)->use_count;
                node = node->next;
            } while (node != &desc->partitions);

            if (partition_count != 1 || free_count + total_use_count + 1 != node_count_per_partition) {
                uxs::println("\n------ \033[0;35mWARNING!\033[0m Unallocated objects of size {} and alignment {}",
                             desc->size_and_alignment & 0xffff, desc->size_and_alignment >> 16);
                uxs::println("-- free_count = {}", free_count);
                uxs::println("-- partition_count = {}", partition_count);
                uxs::println("-- total_use_count = {}", total_use_count);
                uxs::println("-- node_count_per_partition = {}", node_count_per_partition);
                result = false;
            }
        }

        desc = desc->next_pool;
    } while (desc != desc0);

    uxs::detail::g_global_pool.reset(nullptr);
    return result;
}

}  // namespace

class MyTestSystem : public uxs_testsuite::TestSystem {
 public:
    explicit MyTestSystem(uxs::db::value settings) : TestSystem(std::move(settings)) {}

 protected:
    int cleanup() override {
        const int result = TestSystem::cleanup();
        if (result != 0) { return result; }
        if (!dump_and_destroy_global_pool()) { return -1; }
        return 0;
    }
};

int main(int argc, const char* argv[]) {  // NOLINT(bugprone-exception-escape)
    try {
        uxs::println("Tests version: {}", STR(VERSION));
        uxs::println("UXS version: {}", STR(VERSION_UXS));
        uxs::println("UXS-legacy version: {}", STR(VERSION_UXS_LEGACY));
#if defined(_MSC_VER)
        uxs::println("_MSC_VER: {}", _MSC_VER);
#endif
#if defined(__GNUC__)
        uxs::println("__GNUC__: {}", __GNUC__);
#endif
#if defined(__GLIBCXX__)
        uxs::println("__GLIBCXX__: {}", __GLIBCXX__);
#endif
#if defined(_LIBCPP_VERSION)
        uxs::println("_LIBCPP_VERSION: {}", _LIBCPP_VERSION);
#endif

        const int result = uxs_testsuite::TestSystem::create<MyTestSystem>(est::as_span(argv, argc));
        if (result != 0) { return result; }

        return uxs_testsuite::TestSystem::instance().run_tests();

    } catch (const std::exception& ex) {
        uxs::println("\n\033[0;31mexception caught: \033[0m ({})", ex.what());
        return -1;
    }
}

#pragma once

#include <uxs/memory.h>
#include <uxs/raw_ptr.h>

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <type_traits>
#include <unordered_map>
#include <utility>

namespace uxs_testsuite {

struct AllocStats {
    std::uint32_t ref_count = 1;
    std::uint64_t alloc_count = 0;
    std::uint64_t alloc_detected = 0;
    std::unordered_map<void*, std::size_t> ptrs;
};

template<typename Ty>
class TestAllocator {
 public:
    using value_type = typename std::remove_cv<Ty>::type;
    using propagate_on_container_copy_assignment = std::false_type;
    using propagate_on_container_move_assignment = std::true_type;
    using propagate_on_container_swap = std::true_type;
    using is_always_equal = std::false_type;

    TestAllocator() : alloc_stats_(new AllocStats) {}
    ~TestAllocator() { reset(); }

    TestAllocator(const TestAllocator& other) noexcept : alloc_stats_(other.alloc_stats_) {
        if (alloc_stats_) { ++alloc_stats_->ref_count; }
    }
    TestAllocator& operator=(const TestAllocator& other) noexcept {
        if (this == &other) { return *this; }
        if (alloc_stats_ != other.alloc_stats_) { reset(other.alloc_stats_); }
        return *this;
    }

    template<typename Ty2>
    TestAllocator(const TestAllocator<Ty2>& other) noexcept : alloc_stats_(other.alloc_stats_) {
        if (alloc_stats_) { ++alloc_stats_->ref_count; }
    }
    template<typename Ty2>
    TestAllocator& operator=(const TestAllocator<Ty2>& other) noexcept {
        if (this == &other) { return *this; }
        if (alloc_stats_ != other.alloc_stats_) { reset(other.alloc_stats_); }
        return *this;
    }

    TestAllocator select_on_container_copy_construction() const noexcept { return *this; }

    Ty* allocate(std::size_t sz) {
        alloc_stats_->alloc_count += sz;
        alloc_stats_->alloc_detected += sz;
        Ty* p = std::allocator<Ty>().allocate(sz);
        alloc_stats_->ptrs.emplace(p, sz);
        return p;
    }

    void deallocate(Ty* p, std::size_t sz) {
        const auto it = alloc_stats_->ptrs.find(p);
        assert(it != alloc_stats_->ptrs.end() && it->second == sz);
        alloc_stats_->ptrs.erase(it);
        alloc_stats_->alloc_count -= sz;
        std::allocator<Ty>().deallocate(p, sz);
    }

    void swap(TestAllocator& other) noexcept { std::swap(alloc_stats_, other.alloc_stats_); }

    template<typename Ty2>
    bool is_equal_to(const TestAllocator<Ty2>& other) const noexcept {
        return alloc_stats_ == other.alloc_stats_;
    }

    std::uint64_t get_alloc_count() const { return alloc_stats_->alloc_count; }
    std::uint64_t get_alloc_detected() const { return alloc_stats_->alloc_detected; }
    void reset_alloc_detected() { alloc_stats_->alloc_detected = 0; }

 private:
    template<typename>
    friend class TestAllocator;

    uxs::raw_ptr<AllocStats> alloc_stats_;

    void reset(uxs::raw_ptr<AllocStats> stats = {}) {
        if (stats) { ++stats->ref_count; }
        if (alloc_stats_ && --alloc_stats_->ref_count == 0) {
            assert(alloc_stats_->ptrs.empty());
            delete alloc_stats_.get();
        }
        alloc_stats_ = stats;
    }
};

template<typename Ty1, typename Ty2>
bool operator==(const TestAllocator<Ty1>& lhs, const TestAllocator<Ty2>& rhs) noexcept {
    return lhs.is_equal_to(rhs);
}
template<typename Ty1, typename Ty2>
bool operator!=(const TestAllocator<Ty1>& lhs, const TestAllocator<Ty2>& rhs) noexcept {
    return !(lhs == rhs);
}

template<typename Ty>
class UnfriendlyTestAllocator : public TestAllocator<Ty> {
 public:
    using propagate_on_container_copy_assignment = std::true_type;
    using propagate_on_container_move_assignment = std::false_type;

    UnfriendlyTestAllocator() = default;
    ~UnfriendlyTestAllocator() = default;

    UnfriendlyTestAllocator(const UnfriendlyTestAllocator& other) noexcept : TestAllocator<Ty>(other) {}
    UnfriendlyTestAllocator& operator=(const UnfriendlyTestAllocator& other) noexcept {
        TestAllocator<Ty>::operator=(other);
        return *this;
    }

    template<typename Ty2>
    UnfriendlyTestAllocator(const UnfriendlyTestAllocator<Ty2>& other) noexcept : TestAllocator<Ty>(other) {}
    template<typename Ty2>
    UnfriendlyTestAllocator& operator=(const UnfriendlyTestAllocator<Ty2>& other) noexcept {
        TestAllocator<Ty>::operator=(other);
        return *this;
    }

    UnfriendlyTestAllocator select_on_container_copy_construction() const noexcept { return *this; }
};

static_assert(est::is_allocator<std::allocator<int>>::value, "");
static_assert(est::is_allocator<TestAllocator<int>>::value, "");
static_assert(est::is_allocator<UnfriendlyTestAllocator<int>>::value, "");
static_assert(!est::is_allocator<int>::value, "");

static_assert(!std::allocator_traits<std::allocator<int>>::propagate_on_container_copy_assignment::value, "");
static_assert(!std::allocator_traits<TestAllocator<int>>::propagate_on_container_copy_assignment::value, "");
static_assert(std::allocator_traits<UnfriendlyTestAllocator<int>>::propagate_on_container_copy_assignment::value, "");

static_assert(std::allocator_traits<std::allocator<int>>::propagate_on_container_move_assignment::value, "");
static_assert(std::allocator_traits<TestAllocator<int>>::propagate_on_container_move_assignment::value, "");
static_assert(!std::allocator_traits<UnfriendlyTestAllocator<int>>::propagate_on_container_move_assignment::value, "");

static_assert(std::allocator_traits<TestAllocator<int>>::propagate_on_container_swap::value, "");
static_assert(std::allocator_traits<UnfriendlyTestAllocator<int>>::propagate_on_container_swap::value, "");

static_assert(std::allocator_traits<std::allocator<int>>::is_always_equal::value, "");
static_assert(!std::allocator_traits<TestAllocator<int>>::is_always_equal::value, "");
static_assert(!std::allocator_traits<UnfriendlyTestAllocator<int>>::is_always_equal::value, "");

}  // namespace uxs_testsuite

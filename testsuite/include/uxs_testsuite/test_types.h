#pragma once

#include <uxs/io/ibuf.h>
#include <uxs/io/iobuf.h>
#include <uxs/serialize.h>

#include <cstdint>
#include <string>
#include <type_traits>
#include <utility>

namespace uxs_testsuite {

class TestType {
 public:
    static std::int64_t not_empty_count;
    static std::int64_t instance_count;

 public:
    TestType() { ++instance_count; }
    TestType(int x) : text_(std::to_string(x)) {
        ++instance_count;
        ++not_empty_count;
    }

    ~TestType() {
        if (!text_.empty()) { --not_empty_count; }
        --instance_count;
    }

    TestType(const TestType& other) : text_(other.text_) {
        ++instance_count;
        if (!text_.empty()) { ++not_empty_count; }
    }

    TestType(TestType&& other) noexcept : text_(std::move(other.text_)) {
        ++instance_count;
        other.text_.clear();
    }

    TestType& operator=(const TestType& other) {
        if (this == &other) { return *this; }
        if (!text_.empty()) { --not_empty_count; }
        text_ = other.text_;
        if (!text_.empty()) { ++not_empty_count; }
        return *this;
    }

    TestType& operator=(TestType&& other) noexcept {
        if (this == &other) { return *this; }
        if (!text_.empty()) { --not_empty_count; }
        text_ = std::move(other.text_);
        other.text_.clear();
        return *this;
    }

    bool empty() const { return text_.empty(); }

    void set(int x) {
        if (!text_.empty()) { --not_empty_count; }
        text_ = std::to_string(x);
        if (!text_.empty()) { ++not_empty_count; }
    }

    TestType& operator=(const int&) = delete;
    TestType& operator=(int&&) = delete;
    TestType& operator=(int) = delete;

    explicit operator std::string() const { return "'" + text_ + "'"; }
    explicit operator int() const {
        int v = 0;
        for (char ch : text_) { v = 10 * v + ch - '0'; }
        return v;
    }

    friend bool operator==(const TestType& lhs, const TestType& rhs) {
        return static_cast<int>(lhs) == static_cast<int>(rhs);
    }
    friend bool operator<(const TestType& lhs, const TestType& rhs) {
        return static_cast<int>(lhs) < static_cast<int>(rhs);
    }
    friend bool operator==(const TestType& lhs, int rhs) { return static_cast<int>(lhs) == rhs; }
    friend bool operator<(const TestType& lhs, int rhs) { return static_cast<int>(lhs) < rhs; }
    friend bool operator==(int lhs, const TestType& rhs) { return lhs == static_cast<int>(rhs); }
    friend bool operator<(int lhs, const TestType& rhs) { return lhs < static_cast<int>(rhs); }

    friend uxs::bibuf& operator>>(uxs::bibuf& is, TestType& v) { return is >> v.text_; }
    friend uxs::biobuf& operator<<(uxs::biobuf& os, const TestType& v) { return os << v.text_; }

 private:
    std::string text_;
};

class TestThrowingMoveType : public TestType {
 public:
    TestThrowingMoveType() = default;
    TestThrowingMoveType(int x) : TestType(x) {}
    ~TestThrowingMoveType() = default;

    TestThrowingMoveType(const TestThrowingMoveType&) = default;
    TestThrowingMoveType& operator=(const TestThrowingMoveType&) = default;

    TestThrowingMoveType(TestThrowingMoveType&& other) : TestType(std::move(other)) {}
    TestThrowingMoveType& operator=(TestThrowingMoveType&& other) {
        TestType::operator=(std::move(other));
        return *this;
    }

    TestThrowingMoveType& operator=(const int&) = delete;  // NOLINT(bugprone-derived-method-shadowing-base-method)
    TestThrowingMoveType& operator=(int&&) = delete;       // NOLINT(bugprone-derived-method-shadowing-base-method)
    TestThrowingMoveType& operator=(int) = delete;         // NOLINT(bugprone-derived-method-shadowing-base-method)
};

static_assert(std::is_default_constructible<TestType>::value, "");
static_assert(std::is_copy_constructible<TestType>::value, "");
static_assert(std::is_nothrow_move_constructible<TestType>::value, "");
static_assert(std::is_copy_assignable<TestType>::value, "");
static_assert(std::is_nothrow_move_assignable<TestType>::value, "");
static_assert(!std::is_assignable<TestType&, const int&>::value, "");
static_assert(!std::is_assignable<TestType&, int&&>::value, "");
static_assert(!std::is_assignable<TestType&, int>::value, "");

static_assert(std::is_default_constructible<TestThrowingMoveType>::value, "");
static_assert(std::is_copy_constructible<TestThrowingMoveType>::value, "");
static_assert(std::is_move_constructible<TestThrowingMoveType>::value, "");
static_assert(!std::is_nothrow_move_constructible<TestThrowingMoveType>::value, "");
static_assert(std::is_copy_assignable<TestThrowingMoveType>::value, "");
static_assert(std::is_move_assignable<TestThrowingMoveType>::value, "");
static_assert(!std::is_nothrow_move_assignable<TestThrowingMoveType>::value, "");
static_assert(!std::is_assignable<TestThrowingMoveType&, const int&>::value, "");
static_assert(!std::is_assignable<TestThrowingMoveType&, int&&>::value, "");
static_assert(!std::is_assignable<TestThrowingMoveType&, int>::value, "");

}  // namespace uxs_testsuite

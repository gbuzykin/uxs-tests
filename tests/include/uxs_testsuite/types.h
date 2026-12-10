#pragma once

#include <uxs/io/ibuf.h>
#include <uxs/io/iobuf.h>
#include <uxs/serialize.h>

#include <cstdint>
#include <string>
#include <type_traits>
#include <utility>

namespace uxs_testsuite {

struct T {
    std::string text;
    static int64_t not_empty_count;
    static int64_t instance_count;

    T() { ++instance_count; }
    T(int a) : text(std::to_string(a)) {
        ++instance_count;
        ++not_empty_count;
    }

    ~T() {
        if (!text.empty()) { --not_empty_count; }
        --instance_count;
    }

    T(const T& t) : text(t.text) {
        ++instance_count;
        if (!text.empty()) { ++not_empty_count; }
    }
    T& operator=(const T& t) {
        if (!text.empty()) { --not_empty_count; }
        text = t.text;
        if (!text.empty()) { ++not_empty_count; }
        return *this;
    }

    T(T&& t) noexcept : text(std::move(t.text)) {
        ++instance_count;
        t.text.clear();
    }
    T& operator=(T&& t) noexcept {
        if (!text.empty()) { --not_empty_count; }
        text = std::move(t.text);
        t.text.clear();
        return *this;
    }

    bool empty() const { return text.empty(); }
    void set(int a) {
        if (!text.empty()) { --not_empty_count; }
        text = std::to_string(a);
        if (!text.empty()) { ++not_empty_count; }
    }

    T& operator=(const int&) = delete;
    T& operator=(int&&) = delete;
    T& operator=(int) = delete;

    explicit operator std::string() const { return "'" + text + "'"; }
    explicit operator int() const {
        int v = 0;
        for (char ch : text) { v = 10 * v + ch - '0'; }
        return v;
    }

    friend bool operator==(const T& t1, const T& t2) { return static_cast<int>(t1) == static_cast<int>(t2); }
    friend bool operator<(const T& t1, const T& t2) { return static_cast<int>(t1) < static_cast<int>(t2); }
    friend bool operator==(const T& t, int a) { return static_cast<int>(t) == a; }
    friend bool operator<(const T& t, int a) { return static_cast<int>(t) < a; }
    friend bool operator==(int a, const T& t) { return a == static_cast<int>(t); }
    friend bool operator<(int a, const T& t) { return a < static_cast<int>(t); }
};

struct T_ThrowingMove : T {
    T_ThrowingMove() = default;
    T_ThrowingMove(int a) : T(a) {}
    ~T_ThrowingMove() = default;

    T_ThrowingMove(const T_ThrowingMove&) = default;
    T_ThrowingMove& operator=(const T_ThrowingMove&) = default;

    T_ThrowingMove(T_ThrowingMove&& t) : T(std::move(t)) {}
    T_ThrowingMove& operator=(T_ThrowingMove&& t) {
        T::operator=(std::move(t));
        return *this;
    }

    T_ThrowingMove& operator=(const int&) = delete;  // NOLINT(bugprone-derived-method-shadowing-base-method)
    T_ThrowingMove& operator=(int&&) = delete;       // NOLINT(bugprone-derived-method-shadowing-base-method)
    T_ThrowingMove& operator=(int) = delete;         // NOLINT(bugprone-derived-method-shadowing-base-method)
};

static_assert(std::is_default_constructible<T>::value, "");
static_assert(std::is_copy_constructible<T>::value, "");
static_assert(std::is_nothrow_move_constructible<T>::value, "");
static_assert(std::is_copy_assignable<T>::value, "");
static_assert(std::is_nothrow_move_assignable<T>::value, "");
static_assert(!std::is_assignable<T&, const int&>::value, "");
static_assert(!std::is_assignable<T&, int&&>::value, "");
static_assert(!std::is_assignable<T&, int>::value, "");

static_assert(std::is_default_constructible<T_ThrowingMove>::value, "");
static_assert(std::is_copy_constructible<T_ThrowingMove>::value, "");
static_assert(std::is_move_constructible<T_ThrowingMove>::value, "");
static_assert(!std::is_nothrow_move_constructible<T_ThrowingMove>::value, "");
static_assert(std::is_copy_assignable<T_ThrowingMove>::value, "");
static_assert(std::is_move_assignable<T_ThrowingMove>::value, "");
static_assert(!std::is_nothrow_move_assignable<T_ThrowingMove>::value, "");
static_assert(!std::is_assignable<T_ThrowingMove&, const int&>::value, "");
static_assert(!std::is_assignable<T_ThrowingMove&, int&&>::value, "");
static_assert(!std::is_assignable<T_ThrowingMove&, int>::value, "");

}  // namespace uxs_testsuite

namespace uxs {

inline bibuf& operator>>(bibuf& is, uxs_testsuite::T& v) { return is >> v.text; }
inline biobuf& operator<<(biobuf& os, const uxs_testsuite::T& v) { return os << v.text; }

inline bibuf& operator>>(bibuf& is, uxs_testsuite::T_ThrowingMove& v) { return is >> v.text; }
inline biobuf& operator<<(biobuf& os, const uxs_testsuite::T_ThrowingMove& v) { return os << v.text; }

}  // namespace uxs

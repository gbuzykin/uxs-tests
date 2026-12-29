#include "math.h"

#include "uxs_testsuite/suite.h"

#include <stdexcept>

#define MUST_THROW(...) \
    do { \
        try { \
            __VA_ARGS__; \
            throw std::runtime_error(uxs_testsuite::report_error(__FILE__, __LINE__, #__VA_ARGS__)); \
        } catch (const uxs::bad_variant_access& e) { (void)e; } \
    } while (false)

using uxs_testsuite::TestThrowingMoveType;
using uxs_testsuite::TestType;

namespace uxs {
namespace variant_id {
constexpr variant_id_t test_variant_id = uxs::variant_id::custom + 5;
constexpr variant_id_t test_dyn_variant_id = uxs::variant_id::custom + 6;
}  // namespace variant_id

UXS_DECLARE_VARIANT_TYPE(TestType, uxs::variant_id::test_variant_id);
UXS_DECLARE_VARIANT_TYPE(TestThrowingMoveType, uxs::variant_id::test_dyn_variant_id);
}  // namespace uxs

bool uxs::variant_type_impl<TestType>::convert_from(variant_id_t type, void* to, const void* from) {
    if (type != uxs::variant_id::string) { return false; }
    static_cast<TestType*>(to)->set(uxs::from_string<int>(*static_cast<const std::string*>(from)));
    return true;
}

bool uxs::variant_type_impl<TestType>::convert_to(variant_id_t type, void* to, const void* from) {
    if (type != uxs::variant_id::string) { return false; }
    *static_cast<std::string*>(to) = uxs::to_string(static_cast<int>(*static_cast<const TestType*>(from)));
    return true;
}

bool uxs::variant_type_impl<TestThrowingMoveType>::convert_from(variant_id_t type, void* to, const void* from) {
    if (type != uxs::variant_id::string) { return false; }
    static_cast<TestThrowingMoveType*>(to)->set(uxs::from_string<int>(*static_cast<const std::string*>(from)));
    return true;
}

bool uxs::variant_type_impl<TestThrowingMoveType>::convert_to(variant_id_t type, void* to, const void* from) {
    if (type != uxs::variant_id::string) { return false; }
    *static_cast<std::string*>(to) = uxs::to_string(static_cast<int>(*static_cast<const TestThrowingMoveType*>(from)));
    return true;
}

UXS_IMPLEMENT_VARIANT_TYPE(TestType, convert_from, convert_to);
UXS_IMPLEMENT_VARIANT_TYPE(TestThrowingMoveType, convert_from, convert_to);

namespace {

ADD_TEST_CASE_2("", "variant") {  // default constructor
    uxs::variant v;
    VERIFY(!v.has_value() && v.type() == uxs::variant_id::invalid);
}

ADD_TEST_CASE_2("", "variant") {  // default value constructor

    {  // placement
        uxs::variant v(uxs::variant_id::test_variant_id);
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_variant_id && v.as<TestType>().empty());
    }

    {  // dynamic alloc
        uxs::variant v(uxs::variant_id::test_dyn_variant_id);
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_dyn_variant_id &&
               v.as<TestThrowingMoveType>().empty());
    }

    VERIFY(TestType::instance_count == 0);
    VERIFY(TestThrowingMoveType::instance_count == 0);
}

ADD_TEST_CASE_2("", "variant") {  // copy constructor
    {
        uxs::variant v_from;
        uxs::variant v(v_from);
        VERIFY(!v.has_value() && v.type() == uxs::variant_id::invalid);
    }

    {  // placement
        uxs::variant v_from(est::in_place_type_t<TestType>{}, 100);
        uxs::variant v(v_from);
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_variant_id && v.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 2);
    }

    {  // dynamic alloc (COW pointer)
        uxs::variant v_from(est::in_place_type_t<TestThrowingMoveType>{}, 100);
        uxs::variant v(v_from);
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_dyn_variant_id && v.as<TestThrowingMoveType>() == 100);
        VERIFY(v.as<const TestThrowingMoveType&>() == 100);
        VERIFY(TestType::not_empty_count == 1);
        v.as<TestThrowingMoveType&>().set(200);
        VERIFY(TestType::not_empty_count == 2);
        TestThrowingMoveType v1 = v.as<TestThrowingMoveType&&>();
        VERIFY(TestType::not_empty_count == 2);
    }

    VERIFY(TestType::instance_count == 0);
    VERIFY(TestThrowingMoveType::instance_count == 0);
}

ADD_TEST_CASE_2("", "variant") {  // move constructor
    {
        uxs::variant v_from;
        uxs::variant v(std::move(v_from));
        VERIFY(!v.has_value() && v.type() == uxs::variant_id::invalid);
    }

    {  // placement
        uxs::variant v_from(est::in_place_type_t<TestType>{}, 100);
        uxs::variant v(std::move(v_from));
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_variant_id && v.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 1);
    }

    {  // dynamic alloc
        uxs::variant v_from(est::in_place_type_t<TestThrowingMoveType>{}, 100);
        uxs::variant v(std::move(v_from));
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_dyn_variant_id && v.as<TestThrowingMoveType>() == 100);
        VERIFY(TestType::not_empty_count == 1);
    }

    VERIFY(TestType::instance_count == 0);
    VERIFY(TestThrowingMoveType::instance_count == 0);
}

ADD_TEST_CASE_2("", "variant") {  // copy with conversion
    {
        uxs::variant v_from;
        uxs::variant v(uxs::variant_id::test_variant_id, v_from);
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_variant_id && v.as<TestType>().empty());
    }

    {  // placement
        uxs::variant v_from(std::string("100"));
        uxs::variant v_from2(est::in_place_type_t<TestType>{}, 200);
        uxs::variant v(uxs::variant_id::test_variant_id, v_from);
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_variant_id && v.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        uxs::variant v2(uxs::variant_id::test_variant_id, v_from2);
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_variant_id && v2.as<TestType>() == 200);
        VERIFY(TestType::not_empty_count == 3);
    }

    {  // dynamic alloc
        uxs::variant v_from(std::string("100"));
        uxs::variant v_from2(est::in_place_type_t<TestThrowingMoveType>{}, 200);
        uxs::variant v(uxs::variant_id::test_dyn_variant_id, v_from);
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_dyn_variant_id && v.as<TestThrowingMoveType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        uxs::variant v2(uxs::variant_id::test_dyn_variant_id, v_from2);
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_dyn_variant_id &&
               v2.as<TestThrowingMoveType>() == 200);
        VERIFY(TestType::not_empty_count == 2);
    }

    VERIFY(TestType::instance_count == 0);
    VERIFY(TestThrowingMoveType::instance_count == 0);
}

ADD_TEST_CASE_2("", "variant") {  // copy assignment
    {
        uxs::variant v_from;
        uxs::variant v;
        v = v_from;  // empty <- empty
        VERIFY(!v.has_value() && v.type() == uxs::variant_id::invalid);
    }

    {  // placement
        uxs::variant v_from(est::in_place_type_t<TestType>{}, 100);
        uxs::variant v_from2(est::in_place_type_t<TestType>{}, 200);
        uxs::variant v;
        v = v_from;  // empty <- not empty
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_variant_id && v.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 3);

        uxs::variant v2(std::string("long enough for memory allocation"));
        v2 = v;  // not empty <- not empty (reconstruction)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_variant_id && v2.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 4);

        v2 = v_from2;  // not empty <- not empty (assignment)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_variant_id && v2.as<TestType>() == 200);
        VERIFY(TestType::not_empty_count == 4);

        uxs::variant v_empty;
        v2 = v_empty;  // not empty <- empty
        VERIFY(TestType::not_empty_count == 3);
    }

    {  // dynamic alloc (COW pointer)
        uxs::variant v_from(est::in_place_type_t<TestThrowingMoveType>{}, 100);
        uxs::variant v_from2(est::in_place_type_t<TestThrowingMoveType>{}, 200);
        uxs::variant v;
        v = v_from;  // empty <- not empty
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_dyn_variant_id && v.as<TestThrowingMoveType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        uxs::variant v2(std::string("long enough for memory allocation"));
        v2 = v;  // not empty <- not empty (reconstruction)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_dyn_variant_id &&
               v2.as<TestThrowingMoveType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        v2 = v_from2;  // not empty <- not empty (assignment)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_dyn_variant_id &&
               v2.as<TestThrowingMoveType>() == 200);
        VERIFY(TestType::not_empty_count == 2);

        uxs::variant v_empty;
        v2 = v_empty;  // not empty <- empty
        VERIFY(TestType::not_empty_count == 2);
    }

    VERIFY(TestType::instance_count == 0);
    VERIFY(TestThrowingMoveType::instance_count == 0);
}

ADD_TEST_CASE_2("", "variant") {  // move assignment
    {
        uxs::variant v_from;
        uxs::variant v;
        v = std::move(v_from);  // empty <- empty
        VERIFY(!v.has_value() && v.type() == uxs::variant_id::invalid);
    }

    {  // placement
        uxs::variant v_from(est::in_place_type_t<TestType>{}, 100);
        uxs::variant v_from2(est::in_place_type_t<TestType>{}, 200);
        uxs::variant v;
        v = std::move(v_from);  // empty <- not empty
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_variant_id && v.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        uxs::variant v2(std::string("long enough for memory allocation"));
        v2 = std::move(v);  // not empty <- not empty (reconstruction)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_variant_id && v2.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        v2 = std::move(v_from2);  // not empty <- not empty (assignment)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_variant_id && v2.as<TestType>() == 200);
        VERIFY(TestType::not_empty_count == 1);

        uxs::variant v_empty;
        v2 = std::move(v_empty);  // not empty <- empty
        VERIFY(TestType::not_empty_count == 0);
    }

    {  // dynamic alloc (COW pointer)
        uxs::variant v_from(est::in_place_type_t<TestThrowingMoveType>{}, 100);
        uxs::variant v_from2(est::in_place_type_t<TestThrowingMoveType>{}, 200);
        uxs::variant v;
        v = std::move(v_from);  // empty <- not empty
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_dyn_variant_id && v.as<TestThrowingMoveType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        uxs::variant v2(std::string("long enough for memory allocation"));
        v2 = std::move(v);  // not empty <- not empty (reconstruction)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_dyn_variant_id &&
               v2.as<TestThrowingMoveType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        v2 = std::move(v_from2);  // not empty <- not empty (assignment)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_dyn_variant_id &&
               v2.as<TestThrowingMoveType>() == 200);
        VERIFY(TestType::not_empty_count == 1);

        uxs::variant v_empty;
        v2 = std::move(v_empty);  // not empty <- empty
        VERIFY(TestType::not_empty_count == 0);
    }

    VERIFY(TestType::instance_count == 0);
    VERIFY(TestThrowingMoveType::instance_count == 0);
}

ADD_TEST_CASE_2("", "variant") {  // value assignment

    {  // placement
        uxs::variant v;
        v = TestType(100);  // empty <- not empty
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_variant_id && v.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 1);

        uxs::variant v2(std::string("long enough for memory allocation"));
        v2 = TestType(100);  // not empty <- not empty (reconstruction)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_variant_id && v2.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        v2 = TestType(200);  // not empty <- not empty (assignment)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_variant_id && v2.as<TestType>() == 200);
        VERIFY(TestType::not_empty_count == 2);

        v2.reset();  // reset
        VERIFY(TestType::not_empty_count == 1);
    }

    {  // dynamic alloc (COW pointer)
        uxs::variant v;
        v = TestThrowingMoveType(100);  // empty <- not empty
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_dyn_variant_id && v.as<TestThrowingMoveType>() == 100);
        VERIFY(TestType::not_empty_count == 1);

        uxs::variant v2(std::string("long enough for memory allocation"));
        v2 = TestThrowingMoveType(100);  // not empty <- not empty (reconstruction)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_dyn_variant_id &&
               v2.as<TestThrowingMoveType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        v2 = TestThrowingMoveType(200);  // not empty <- not empty (assignment)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_dyn_variant_id &&
               v2.as<TestThrowingMoveType>() == 200);
        VERIFY(TestType::not_empty_count == 2);

        v2.reset();  // reset
        VERIFY(TestType::not_empty_count == 1);
    }

    VERIFY(TestType::instance_count == 0);
    VERIFY(TestThrowingMoveType::instance_count == 0);
}

ADD_TEST_CASE_2("", "variant") {  // value emplacement

    {  // placement
        uxs::variant v;
        v.emplace<TestType>(100);  // empty <- not empty
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_variant_id && v.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 1);

        uxs::variant v2(std::string("long enough for memory allocation"));
        v2.emplace<TestType>(100);  // not empty <- not empty (reconstruction)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_variant_id && v2.as<TestType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        v2.emplace<TestType>(200);  // not empty <- not empty (assignment)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_variant_id && v2.as<TestType>() == 200);
        VERIFY(TestType::not_empty_count == 2);

        v2.reset();  // reset
        VERIFY(TestType::not_empty_count == 1);
    }

    {  // dynamic alloc (COW pointer)
        uxs::variant v;
        v.emplace<TestThrowingMoveType>(100);  // empty <- not empty
        VERIFY(v.has_value() && v.type() == uxs::variant_id::test_dyn_variant_id && v.as<TestThrowingMoveType>() == 100);
        VERIFY(TestType::not_empty_count == 1);

        uxs::variant v2(std::string("long enough for memory allocation"));
        v2.emplace<TestThrowingMoveType>(100);  // not empty <- not empty (reconstruction)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_dyn_variant_id &&
               v2.as<TestThrowingMoveType>() == 100);
        VERIFY(TestType::not_empty_count == 2);

        v2.emplace<TestThrowingMoveType>(200);  // not empty <- not empty (assignment)
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::test_dyn_variant_id &&
               v2.as<TestThrowingMoveType>() == 200);
        VERIFY(TestType::not_empty_count == 2);

        v2.reset();  // reset
        VERIFY(TestType::not_empty_count == 1);
    }

    VERIFY(TestType::instance_count == 0);
    VERIFY(TestThrowingMoveType::instance_count == 0);
}

ADD_TEST_CASE_2("", "variant") {  // value comparison
    {
        uxs::variant v;
        uxs::variant v2;
        VERIFY(v != "hello" && "hello" != v);
        VERIFY(v != 100 && 100 != v);
        VERIFY(v != 1. && 1. != v);
        VERIFY(v == v2);
    }
    {
        uxs::variant v;
        uxs::variant v2;
        v.emplace<TestType>(100);
        VERIFY(v == TestType(100) && TestType(100) == v);
        VERIFY(v == "100" && "100" == v);
        VERIFY(v != 100 && 100 != v);
        VERIFY(v != v2 && v2 != v);
    }
    {
        uxs::variant v("100");
        uxs::variant v2;
        VERIFY(v == TestType(100) && TestType(100) == v);
        VERIFY(v == "100" && "100" == v);
        VERIFY(v == 100 && 100 == v);
        VERIFY(v != v2 && v2 != v);
    }
    {
        uxs::variant v;
        uxs::variant v2;
        v.emplace<TestThrowingMoveType>(100);
        VERIFY(v == TestThrowingMoveType(100) && TestThrowingMoveType(100) == v);
        VERIFY(v == "100" && "100" == v);
        VERIFY(v != 100 && 100 != v);
        VERIFY(v != v2 && v2 != v);
    }
    {
        uxs::variant v(TestType(100));
        uxs::variant v2("100");
        uxs::variant v3(100);
        VERIFY(v == v2 && v2 == v);
        VERIFY(v != v3 && v3 != v);
    }
    {
        uxs::variant v(TestThrowingMoveType(100));
        uxs::variant v2("100");
        uxs::variant v3(100);
        VERIFY(v == v2 && v2 == v);
        VERIFY(v != v3 && v3 != v);
        VERIFY(v2 == v3 && v3 == v2);
    }
}

ADD_TEST_CASE_2("", "variant") {
    {
        uxs::variant v;
        VERIFY(!v.has_value() && v.type() == uxs::variant_id::invalid);

        uxs::variant v2(v);
        VERIFY(!v2.has_value() && v2.type() == uxs::variant_id::invalid);

        uxs::variant v3(std::move(v));
        VERIFY(!v3.has_value() && v3.type() == uxs::variant_id::invalid);
        VERIFY(!v.has_value() && v.type() == uxs::variant_id::invalid);  // NOLINT(bugprone-use-after-move)

        uxs::variant v4(uxs::variant_id::string, v2);
        VERIFY(v4.has_value() && v4.type() == uxs::variant_id::string && v4 == "");
        v4 = "1234567890123456789012345678901234567890123456789012345678901234567890";
        VERIFY(v4.has_value() && v4.type() == uxs::variant_id::string &&
               v4 == "1234567890123456789012345678901234567890123456789012345678901234567890");

        uxs::variant v5(uxs::variant_id::invalid, v4);
        VERIFY(!v5.has_value() && v5.type() == uxs::variant_id::invalid);
    }

    {
        uxs::variant v(uxs::variant_id::string);
        v = "1234567890123456789012345678901234567890123456789012345678901234567890";
        VERIFY(v.has_value() && v.type() == uxs::variant_id::string &&
               v == "1234567890123456789012345678901234567890123456789012345678901234567890");

        uxs::variant v2(v);
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::string &&
               v2 == "1234567890123456789012345678901234567890123456789012345678901234567890");

        uxs::variant v3(std::move(v));
        VERIFY(v3.has_value() && v3.type() == uxs::variant_id::string &&
               v3 == "1234567890123456789012345678901234567890123456789012345678901234567890");
    }

    {
        std::string s("1234567890123456789012345678901234567890123456789012345678901234567890");

        uxs::variant v(s);
        VERIFY(v.has_value() && v.type() == uxs::variant_id::string &&
               v == "1234567890123456789012345678901234567890123456789012345678901234567890");

        uxs::variant v2(std::move(s));
        VERIFY(v2.has_value() && v2.type() == uxs::variant_id::string &&
               v2 == "1234567890123456789012345678901234567890123456789012345678901234567890");

        uxs::variant v3(uxs::variant_id::string, 3.123456789);
        VERIFY(v3.has_value() && v3.type() == uxs::variant_id::string && v3 == "3.123456789");
    }

    uxs::variant v;
    std::string s1;
    std::string_view s2;
    bool r = v == v || v == s1 || s1 == v || v == s2 || s2 == v;
    (void)r;
}

ADD_TEST_CASE_2("", "variant") {
    uxs::variant v(std::string{"1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1"});

    VERIFY(v.as<std::string>() == "1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1");
    VERIFY(v.as<math::mat4>() == math::mat4());
    VERIFY(v.convert(uxs::variant_id::matrix4x4));
    VERIFY(v.as<std::string>() == "1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1");
    VERIFY(v.as<math::mat4>() == math::mat4());

    VERIFY(v.convert(uxs::variant_id::string));
    VERIFY(v.as<std::string>() == "1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1");
    VERIFY(v.as<math::mat4>() == math::mat4());

    uxs::variant v1(-234.57);

    VERIFY(v1.as<int>() == -234);
    VERIFY(v1.as<double>() == -234.57);
    VERIFY(v1.as<std::string>() == "-234.57");

    v1.convert(uxs::variant_id::string);

    auto v2 = std::move(v1);
    VERIFY(v2.as<std::string>() == "-234.57");

    auto v3 = v2;
    VERIFY(v3.as<std::string>() == "-234.57");
}

ADD_TEST_CASE_2("", "variant") {
    uxs::variant v(est::in_place_type_t<TestType>{}, 100);
    VERIFY(v.value<std::string>() == "100" && v.value<int>() == 0);
    VERIFY(v.value_or<std::string>("200") == "100" && v.value_or<int>(200) == 200);
}

ADD_TEST_CASE_2("", "variant") {  // invalid
    uxs::variant v;
    VERIFY(v.type() == uxs::variant_id::invalid);
    MUST_THROW(v.as<bool>());
    MUST_THROW(v.as<std::int32_t>());
    MUST_THROW(v.as<std::uint32_t>());
    MUST_THROW(v.as<std::int64_t>());
    MUST_THROW(v.as<std::uint64_t>());
    MUST_THROW(v.as<float>());
    MUST_THROW(v.as<double>());
    MUST_THROW(v.as<std::string>());
}

ADD_TEST_CASE_2("", "variant") {  // bool
    {
        uxs::variant v(true);
        VERIFY(v.type() == uxs::variant_id::boolean);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        MUST_THROW(v.as<std::int64_t>());
        MUST_THROW(v.as<std::uint64_t>());
        MUST_THROW(v.as<float>());
        MUST_THROW(v.as<double>());
        VERIFY(v.as<std::string>() == "true");
    }
    {
        uxs::variant v(false);
        VERIFY(v.type() == uxs::variant_id::boolean);
        VERIFY(v.as<bool>() == false);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        MUST_THROW(v.as<std::int64_t>());
        MUST_THROW(v.as<std::uint64_t>());
        MUST_THROW(v.as<float>());
        MUST_THROW(v.as<double>());
        VERIFY(v.as<std::string>() == "false");
    }
}

ADD_TEST_CASE_2("", "variant") {  // int
    {
        uxs::variant v(0);
        VERIFY(v.type() == uxs::variant_id::integer);
        VERIFY(v.as<bool>() == false);
        VERIFY(v.as<std::int32_t>() == 0);
        VERIFY(v.as<std::uint32_t>() == 0);
        VERIFY(v.as<std::int64_t>() == 0);
        VERIFY(v.as<std::uint64_t>() == 0);
        VERIFY(v.as<float>() == 0.F);
        VERIFY(v.as<double>() == 0.);
        VERIFY(v.as<std::string>() == "0");
    }
    {
        uxs::variant v(123);
        VERIFY(v.type() == uxs::variant_id::integer);
        VERIFY(v.as<bool>() == true);
        VERIFY(v.as<std::int32_t>() == 123);
        VERIFY(v.as<std::uint32_t>() == 123);
        VERIFY(v.as<std::int64_t>() == 123);
        VERIFY(v.as<std::uint64_t>() == 123);
        VERIFY(v.as<float>() == 123.F);
        VERIFY(v.as<double>() == 123.);
        VERIFY(v.as<std::string>() == "123");
    }
    {
        uxs::variant v(-123);
        VERIFY(v.type() == uxs::variant_id::integer);
        VERIFY(v.as<bool>() == true);
        VERIFY(v.as<std::int32_t>() == -123);
        MUST_THROW(v.as<std::uint32_t>());
        VERIFY(v.as<std::int64_t>() == -123);
        MUST_THROW(v.as<std::uint64_t>());
        VERIFY(v.as<float>() == -123.F);
        VERIFY(v.as<double>() == -123.);
        VERIFY(v.as<std::string>() == "-123");
    }
}

ADD_TEST_CASE_2("", "variant") {  // uint
    {
        uxs::variant v(0U);
        VERIFY(v.type() == uxs::variant_id::unsigned_integer);
        VERIFY(v.as<bool>() == false);
        VERIFY(v.as<std::int32_t>() == 0);
        VERIFY(v.as<std::uint32_t>() == 0);
        VERIFY(v.as<std::int64_t>() == 0);
        VERIFY(v.as<std::uint64_t>() == 0);
        VERIFY(v.as<float>() == 0.F);
        VERIFY(v.as<double>() == 0.);
        VERIFY(v.as<std::string>() == "0");
    }
    {
        uxs::variant v(123U);
        VERIFY(v.type() == uxs::variant_id::unsigned_integer);
        VERIFY(v.as<bool>() == true);
        VERIFY(v.as<std::int32_t>() == 123);
        VERIFY(v.as<std::uint32_t>() == 123);
        VERIFY(v.as<std::int64_t>() == 123);
        VERIFY(v.as<std::uint64_t>() == 123);
        VERIFY(v.as<float>() == 123.F);
        VERIFY(v.as<double>() == 123.);
        VERIFY(v.as<std::string>() == "123");
    }
    {
        uxs::variant v(3000000000U);
        VERIFY(v.type() == uxs::variant_id::unsigned_integer);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        VERIFY(v.as<std::uint32_t>() == 3000000000U);
        VERIFY(v.as<std::int64_t>() == 3000000000LL);
        VERIFY(v.as<std::uint64_t>() == 3000000000ULL);
        VERIFY(v.as<float>() == 3.e+9F);
        VERIFY(v.as<double>() == 3.e+9);
        VERIFY(v.as<std::string>() == "3000000000");
    }
}

ADD_TEST_CASE_2("", "variant") {  // int64
    {
        uxs::variant v(std::int64_t(0));
        VERIFY(v.type() == uxs::variant_id::long_integer);
        VERIFY(v.as<bool>() == false);
        VERIFY(v.as<std::int32_t>() == 0);
        VERIFY(v.as<std::uint32_t>() == 0);
        VERIFY(v.as<std::int64_t>() == 0);
        VERIFY(v.as<std::uint64_t>() == 0);
        VERIFY(v.as<float>() == 0.F);
        VERIFY(v.as<double>() == 0.);
        VERIFY(v.as<std::string>() == "0");
    }
    {
        uxs::variant v(std::int64_t(123));
        VERIFY(v.type() == uxs::variant_id::long_integer);
        VERIFY(v.as<bool>() == true);
        VERIFY(v.as<std::int32_t>() == 123);
        VERIFY(v.as<std::uint32_t>() == 123);
        VERIFY(v.as<std::int64_t>() == 123);
        VERIFY(v.as<std::uint64_t>() == 123);
        VERIFY(v.as<float>() == 123.F);
        VERIFY(v.as<double>() == 123.);
        VERIFY(v.as<std::string>() == "123");
    }
    {
        uxs::variant v(std::int64_t(-123));
        VERIFY(v.type() == uxs::variant_id::long_integer);
        VERIFY(v.as<bool>() == true);
        VERIFY(v.as<std::int32_t>() == -123);
        MUST_THROW(v.as<std::uint32_t>());
        VERIFY(v.as<std::int64_t>() == -123);
        MUST_THROW(v.as<std::uint64_t>());
        VERIFY(v.as<float>() == -123.F);
        VERIFY(v.as<double>() == -123.);
        VERIFY(v.as<std::string>() == "-123");
    }
    {
        uxs::variant v(std::int64_t(3000000000LL));
        VERIFY(v.type() == uxs::variant_id::long_integer);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        VERIFY(v.as<std::uint32_t>() == 3000000000U);
        VERIFY(v.as<std::int64_t>() == 3000000000LL);
        VERIFY(v.as<std::uint64_t>() == 3000000000ULL);
        VERIFY(v.as<float>() == 3.e+9F);
        VERIFY(v.as<double>() == 3.e+9);
        VERIFY(v.as<std::string>() == "3000000000");
    }
    {
        uxs::variant v(std::int64_t(-3000000000LL));
        VERIFY(v.type() == uxs::variant_id::long_integer);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        VERIFY(v.as<std::int64_t>() == -3000000000LL);
        MUST_THROW(v.as<std::uint64_t>());
        VERIFY(v.as<float>() == -3.e+9F);
        VERIFY(v.as<double>() == -3.e+9);
        VERIFY(v.as<std::string>() == "-3000000000");
    }
    {
        uxs::variant v(std::int64_t(1000000000000000LL));
        VERIFY(v.type() == uxs::variant_id::long_integer);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        VERIFY(v.as<std::int64_t>() == 1000000000000000LL);
        VERIFY(v.as<std::uint64_t>() == 1000000000000000ULL);
        VERIFY(v.as<float>() == 1.e+15F);
        VERIFY(v.as<double>() == 1.e+15);
        VERIFY(v.as<std::string>() == "1000000000000000");
    }
    {
        uxs::variant v(std::int64_t(-1000000000000000LL));
        VERIFY(v.type() == uxs::variant_id::long_integer);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        VERIFY(v.as<std::int64_t>() == -1000000000000000LL);
        MUST_THROW(v.as<std::uint64_t>());
        VERIFY(v.as<float>() == -1.e+15F);
        VERIFY(v.as<double>() == -1.e+15);
        VERIFY(v.as<std::string>() == "-1000000000000000");
    }
}

ADD_TEST_CASE_2("", "variant") {  // uint64
    {
        uxs::variant v(std::uint64_t(0U));
        VERIFY(v.type() == uxs::variant_id::unsigned_long_integer);
        VERIFY(v.as<bool>() == false);
        VERIFY(v.as<std::int32_t>() == 0);
        VERIFY(v.as<std::uint32_t>() == 0);
        VERIFY(v.as<std::int64_t>() == 0);
        VERIFY(v.as<std::uint64_t>() == 0);
        VERIFY(v.as<float>() == 0.F);
        VERIFY(v.as<double>() == 0.);
        VERIFY(v.as<std::string>() == "0");
    }
    {
        uxs::variant v(std::uint64_t(123U));
        VERIFY(v.type() == uxs::variant_id::unsigned_long_integer);
        VERIFY(v.as<bool>() == true);
        VERIFY(v.as<std::int32_t>() == 123);
        VERIFY(v.as<std::uint32_t>() == 123);
        VERIFY(v.as<std::int64_t>() == 123);
        VERIFY(v.as<std::uint64_t>() == 123);
        VERIFY(v.as<float>() == 123.F);
        VERIFY(v.as<double>() == 123.);
        VERIFY(v.as<std::string>() == "123");
    }
    {
        uxs::variant v(std::uint64_t(3000000000U));
        VERIFY(v.type() == uxs::variant_id::unsigned_long_integer);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        VERIFY(v.as<std::uint32_t>() == 3000000000U);
        VERIFY(v.as<std::int64_t>() == 3000000000LL);
        VERIFY(v.as<std::uint64_t>() == 3000000000ULL);
        VERIFY(v.as<float>() == 3.e+9F);
        VERIFY(v.as<double>() == 3.e+9);
        VERIFY(v.as<std::string>() == "3000000000");
    }
    {
        uxs::variant v(std::uint64_t(1000000000000000U));
        VERIFY(v.type() == uxs::variant_id::unsigned_long_integer);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        VERIFY(v.as<std::int64_t>() == 1000000000000000LL);
        VERIFY(v.as<std::uint64_t>() == 1000000000000000ULL);
        VERIFY(v.as<float>() == 1.e+15F);
        VERIFY(v.as<double>() == 1.e+15);
        VERIFY(v.as<std::string>() == "1000000000000000");
    }
    {
        uxs::variant v(std::uint64_t(10000000000000000000ULL));
        VERIFY(v.type() == uxs::variant_id::unsigned_long_integer);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        MUST_THROW(v.as<std::int64_t>());
        VERIFY(v.as<std::uint64_t>() == 10000000000000000000ULL);
        VERIFY(v.as<float>() == 1.e+19F);
        VERIFY(v.as<double>() == 1.e+19);
        VERIFY(v.as<std::string>() == "10000000000000000000");
    }
}

ADD_TEST_CASE_2("", "variant") {  // double
    {
        uxs::variant v(0.);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        VERIFY(v.as<bool>() == false);
        VERIFY(v.as<std::int32_t>() == 0);
        VERIFY(v.as<std::uint32_t>() == 0);
        VERIFY(v.as<std::int64_t>() == 0);
        VERIFY(v.as<std::uint64_t>() == 0);
        VERIFY(v.as<float>() == 0.F);
        VERIFY(v.as<double>() == 0.);
        VERIFY(v.as<std::string>() == "0");
    }
    {
        uxs::variant v(123.);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        VERIFY(v.as<bool>() == true);
        VERIFY(v.as<std::int32_t>() == 123);
        VERIFY(v.as<std::uint32_t>() == 123);
        VERIFY(v.as<std::int64_t>() == 123);
        VERIFY(v.as<std::uint64_t>() == 123);
        VERIFY(v.as<float>() == 123.F);
        VERIFY(v.as<double>() == 123.);
        VERIFY(v.as<std::string>() == "123");
    }
    {
        uxs::variant v(123.5);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        VERIFY(v.as<bool>() == true);
        VERIFY(v.as<std::int32_t>() == 123);
        VERIFY(v.as<std::uint32_t>() == 123);
        VERIFY(v.as<std::int64_t>() == 123);
        VERIFY(v.as<std::uint64_t>() == 123);
        VERIFY(v.as<float>() == 123.5F);
        VERIFY(v.as<double>() == 123.5);
        VERIFY(v.as<std::string>() == "123.5");
    }
    {
        uxs::variant v(-123.);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        VERIFY(v.as<bool>() == true);
        VERIFY(v.as<std::int32_t>() == -123);
        MUST_THROW(v.as<std::uint32_t>());
        VERIFY(v.as<std::int64_t>() == -123);
        MUST_THROW(v.as<std::uint64_t>());
        VERIFY(v.as<float>() == -123.F);
        VERIFY(v.as<double>() == -123.);
        VERIFY(v.as<std::string>() == "-123");
    }
    {
        uxs::variant v(3.e+9);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        VERIFY(v.as<std::uint32_t>() == 3000000000U);
        VERIFY(v.as<std::int64_t>() == 3000000000LL);
        VERIFY(v.as<std::uint64_t>() == 3000000000ULL);
        VERIFY(v.as<float>() == 3.e+9F);
        VERIFY(v.as<double>() == 3.e+9);
        VERIFY(v.as<std::string>() == "3e+09");
    }
    {
        uxs::variant v(-3.e+9);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        VERIFY(v.as<std::int64_t>() == -3000000000LL);
        MUST_THROW(v.as<std::uint64_t>());
        VERIFY(v.as<float>() == -3.e+9F);
        VERIFY(v.as<double>() == -3.e+9);
        VERIFY(v.as<std::string>() == "-3e+09");
    }
    {
        uxs::variant v(1.e+15);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        VERIFY(v.as<std::int64_t>() == 1000000000000000LL);
        VERIFY(v.as<std::uint64_t>() == 1000000000000000ULL);
        VERIFY(v.as<float>() == 1.e+15F);
        VERIFY(v.as<double>() == 1.e+15);
        VERIFY(v.as<std::string>() == "1e+15");
    }
    {
        uxs::variant v(-1.e+15);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        VERIFY(v.as<std::int64_t>() == -1000000000000000LL);
        MUST_THROW(v.as<std::uint64_t>());
        VERIFY(v.as<float>() == -1.e+15F);
        VERIFY(v.as<double>() == -1.e+15);
        VERIFY(v.as<std::string>() == "-1e+15");
    }
    {
        uxs::variant v(1.e+19);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        MUST_THROW(v.as<std::int64_t>());
        VERIFY(v.as<std::uint64_t>() == 10000000000000000000ULL);
        VERIFY(v.as<float>() == 1.e+19F);
        VERIFY(v.as<double>() == 1.e+19);
        VERIFY(v.as<std::string>() == "1e+19");
    }
    {
        uxs::variant v(-1.e+19);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        MUST_THROW(v.as<std::int64_t>());
        MUST_THROW(v.as<std::uint64_t>());
        VERIFY(v.as<float>() == -1.e+19F);
        VERIFY(v.as<double>() == -1.e+19);
        VERIFY(v.as<std::string>() == "-1e+19");
    }
    {
        uxs::variant v(1.e+25);
        VERIFY(v.type() == uxs::variant_id::double_precision);
        VERIFY(v.as<bool>() == true);
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        MUST_THROW(v.as<std::int64_t>());
        MUST_THROW(v.as<std::uint64_t>());
        VERIFY(v.as<float>() == 1.e+25F);
        VERIFY(v.as<double>() == 1.e+25);
        VERIFY(v.as<std::string>() == "1e+25");
    }
}

ADD_TEST_CASE_2("", "variant") {  // string
    {
        uxs::variant v("hello");
        VERIFY(v.type() == uxs::variant_id::string);
        MUST_THROW(v.as<bool>());
        MUST_THROW(v.as<std::int32_t>());
        MUST_THROW(v.as<std::uint32_t>());
        MUST_THROW(v.as<std::int64_t>());
        MUST_THROW(v.as<std::uint64_t>());
        MUST_THROW(v.as<float>());
        MUST_THROW(v.as<double>());
        VERIFY(v.as<std::string>() == "hello");
    }
    VERIFY(uxs::variant("123").as<std::int32_t>() == 123);
    VERIFY(uxs::variant("-123").as<std::int32_t>() == -123);
    VERIFY(uxs::variant("123").as<std::uint32_t>() == 123);
    VERIFY(uxs::variant("1000000000000000").as<std::int64_t>() == 1000000000000000LL);
    VERIFY(uxs::variant("-1000000000000000").as<std::int64_t>() == -1000000000000000LL);
    VERIFY(uxs::variant("10000000000000000000").as<std::uint64_t>() == 10000000000000000000ULL);
    VERIFY(uxs::variant("12.334567").as<double>() == 12.334567);
}

}  // namespace

#define UXS_EXPORT

#include "uxs_testsuite/allocators.h"

#include <uxs/db/value.h>
#include <uxs/impl/db/value_impl.h>  // IWYU pragma: keep

using namespace uxs_testsuite;

static_assert(std::is_default_constructible<uxs::db::basic_value<char, test_allocator<char>>>::value, "");
static_assert(std::is_nothrow_copy_constructible<uxs::db::basic_value<char, test_allocator<char>>>::value, "");
static_assert(std::is_nothrow_move_constructible<uxs::db::basic_value<char, test_allocator<char>>>::value, "");
static_assert(std::is_nothrow_copy_assignable<uxs::db::basic_value<char, test_allocator<char>>>::value, "");
static_assert(std::is_nothrow_move_assignable<uxs::db::basic_value<char, test_allocator<char>>>::value, "");

UXS_DB_VALUE_INSTANTIATE_IMPLEMENTATION(char, test_allocator<char>);
UXS_DB_VALUE_INSTANTIATE_IMPLEMENTATION(wchar_t, test_allocator<wchar_t>);

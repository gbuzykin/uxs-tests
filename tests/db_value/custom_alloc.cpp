#define UXS_EXPORT

#include "uxs_testsuite/suite.h"

#include <uxs/impl/db/value_impl.h>  // IWYU pragma: keep

using uxs_testsuite::TestAllocator;

STATIC_VERIFY(std::is_default_constructible<uxs::db::basic_value<char, TestAllocator<char>>>::value);
STATIC_VERIFY(std::is_nothrow_copy_constructible<uxs::db::basic_value<char, TestAllocator<char>>>::value);
STATIC_VERIFY(std::is_nothrow_move_constructible<uxs::db::basic_value<char, TestAllocator<char>>>::value);
STATIC_VERIFY(std::is_nothrow_copy_assignable<uxs::db::basic_value<char, TestAllocator<char>>>::value);
STATIC_VERIFY(std::is_nothrow_move_assignable<uxs::db::basic_value<char, TestAllocator<char>>>::value);

UXS_DB_VALUE_INSTANTIATE_IMPLEMENTATION(char, TestAllocator<char>);
UXS_DB_VALUE_INSTANTIATE_IMPLEMENTATION(wchar_t, TestAllocator<wchar_t>);

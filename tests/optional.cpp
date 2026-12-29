#include "uxs_testsuite/suite.h"

#include <uxs/optional.h>

#include <cstdlib>

STATIC_VERIFY(std::is_trivially_copy_constructible<est::optional<int>>::value);
STATIC_VERIFY(std::is_trivially_copy_assignable<est::optional<int>>::value);
STATIC_VERIFY(std::is_trivially_move_constructible<est::optional<int>>::value);
STATIC_VERIFY(std::is_trivially_move_assignable<est::optional<int>>::value);
STATIC_VERIFY(std::is_trivially_destructible<est::optional<int>>::value);

STATIC_VERIFY(!std::is_trivially_copy_constructible<est::optional<std::string>>::value);
STATIC_VERIFY(!std::is_trivially_copy_assignable<est::optional<std::string>>::value);
STATIC_VERIFY(!std::is_trivially_move_constructible<est::optional<std::string>>::value);
STATIC_VERIFY(!std::is_trivially_move_assignable<est::optional<std::string>>::value);
STATIC_VERIFY(!std::is_trivially_destructible<est::optional<std::string>>::value);

STATIC_VERIFY(std::is_copy_constructible<est::optional<std::string>>::value);
STATIC_VERIFY(std::is_copy_assignable<est::optional<std::string>>::value);
STATIC_VERIFY(!std::is_nothrow_copy_constructible<est::optional<std::string>>::value);
STATIC_VERIFY(!std::is_nothrow_copy_assignable<est::optional<std::string>>::value);
STATIC_VERIFY(std::is_nothrow_move_constructible<est::optional<std::string>>::value);
STATIC_VERIFY(std::is_nothrow_move_assignable<est::optional<std::string>>::value);

STATIC_VERIFY(!std::is_copy_constructible<est::optional<std::unique_ptr<int>>>::value);
STATIC_VERIFY(!std::is_copy_assignable<est::optional<std::unique_ptr<int>>>::value);
STATIC_VERIFY(std::is_nothrow_move_constructible<est::optional<std::unique_ptr<int>>>::value);
STATIC_VERIFY(std::is_nothrow_move_assignable<est::optional<std::unique_ptr<int>>>::value);

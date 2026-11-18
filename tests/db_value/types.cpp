#include "uxs_testsuite/types.h"

#include <uxs/db/value.h>
#include <uxs/iterator.h>

static_assert(std::is_nothrow_default_constructible<uxs::db::value>::value, "");
static_assert(std::is_nothrow_copy_constructible<uxs::db::value>::value, "");
static_assert(std::is_nothrow_move_constructible<uxs::db::value>::value, "");
static_assert(std::is_nothrow_copy_assignable<uxs::db::value>::value, "");
static_assert(std::is_nothrow_move_assignable<uxs::db::value>::value, "");
static_assert(est::is_input_iterator<uxs::db::value::iterator>::value, "");

#include "uxs_testsuite/suite.h"

#include <uxs/iterator.h>

STATIC_VERIFY(std::is_nothrow_default_constructible<uxs::db::value>::value);
STATIC_VERIFY(std::is_nothrow_copy_constructible<uxs::db::value>::value);
STATIC_VERIFY(std::is_nothrow_move_constructible<uxs::db::value>::value);
STATIC_VERIFY(std::is_nothrow_copy_assignable<uxs::db::value>::value);
STATIC_VERIFY(std::is_nothrow_move_assignable<uxs::db::value>::value);
STATIC_VERIFY(est::is_input_iterator<uxs::db::value::iterator>::value);

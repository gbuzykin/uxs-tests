#include "uxs_testsuite/suite.h"

#include <uxs-legacy/list.h>
#include <uxs/iterator.h>

using uxs_testsuite::TestType;

STATIC_VERIFY(std::is_nothrow_default_constructible<uxs::list<TestType>>::value);
STATIC_VERIFY(std::is_copy_constructible<uxs::list<TestType>>::value);
STATIC_VERIFY(std::is_nothrow_move_constructible<uxs::list<TestType>>::value);
STATIC_VERIFY(std::is_copy_assignable<uxs::list<TestType>>::value);
STATIC_VERIFY(std::is_nothrow_move_assignable<uxs::list<TestType>>::value);
STATIC_VERIFY(est::is_input_iterator<uxs::list<TestType>::iterator>::value == true);
STATIC_VERIFY(est::is_random_access_iterator<uxs::list<TestType>::iterator>::value == false);

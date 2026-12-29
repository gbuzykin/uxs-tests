#include "uxs_testsuite/suite.h"

#include <uxs-legacy/vector.h>
#include <uxs/iterator.h>

using uxs_testsuite::TestType;

STATIC_VERIFY(std::is_nothrow_default_constructible<uxs::vector<TestType>>::value);
STATIC_VERIFY(std::is_copy_constructible<uxs::vector<TestType>>::value);
STATIC_VERIFY(std::is_nothrow_move_constructible<uxs::vector<TestType>>::value);
STATIC_VERIFY(std::is_copy_assignable<uxs::vector<TestType>>::value);
STATIC_VERIFY(std::is_nothrow_move_assignable<uxs::vector<TestType>>::value);
STATIC_VERIFY(est::is_input_iterator<uxs::vector<TestType>::iterator>::value);
STATIC_VERIFY(est::is_random_access_iterator<uxs::vector<TestType>::iterator>::value);

#include "uxs_testsuite/test_types.h"

#include <uxs/dynarray.h>

namespace uxs {
template class dynarray<uxs_testsuite::TestType, 0>;
template class dynarray<uxs_testsuite::TestThrowingMoveType, 0>;
}  // namespace uxs

#include "uxs_testsuite/test_types.h"

#include <uxs-legacy/vector.h>

namespace uxs {
template class vector<uxs_testsuite::TestType>;
template class vector<uxs_testsuite::TestThrowingMoveType>;
}  // namespace uxs

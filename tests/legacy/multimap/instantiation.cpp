#include "uxs_testsuite/test_types.h"

#include <uxs-legacy/multimap.h>

namespace uxs {
template class multimap<uxs_testsuite::TestType, std::string>;
}  // namespace uxs

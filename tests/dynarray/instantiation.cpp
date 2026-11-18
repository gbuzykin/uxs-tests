#include "uxs_testsuite/types.h"

#include <uxs/dynarray.h>

using namespace uxs_testsuite;

namespace uxs {
template class dynarray<T>;
template class dynarray<T_ThrowingMove>;
}  // namespace uxs

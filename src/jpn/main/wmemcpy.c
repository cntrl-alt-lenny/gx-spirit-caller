/* wmemcpy: thunk — pass `(a, b, c*2)` to memcpy. */

#include <runtime/string.h>

int wmemcpy(int a, int b, int c) {
    return memcpy(a, b, c << 1);
}

/* The same code as in Europe. */
#include "../game/runtime_state.h"

void __call_static_initializers(void) {
    ctor_fn *p = ARM9_CTOR_START;

    while (p != 0 && *p != 0) {
        (*p)();
        p++;
    }
}

#include "game/runtime_state.h"

typedef void (*ctor_fn)(void);
extern ctor_fn ARM9_CTOR_START[];

void __call_static_initializers(void) {
    ctor_fn *p = ARM9_CTOR_START;

    while (p != 0 && *p != 0) {
        (*p)();
        p++;
    }
}

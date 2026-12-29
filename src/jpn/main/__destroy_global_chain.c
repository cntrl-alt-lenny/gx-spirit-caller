#include "../game/runtime_state.h"
#include "../game/destructor.h"

void __destroy_global_chain(void) {
    DestructorNode *n = gGlobalDestructorChain;

    if (n == 0) {
        return;
    }
    do {
        gGlobalDestructorChain = n->next;
        /* Global shutdown passes an extra flag to the destructor. */
        ((void (*)(void *, int))n->dtor)(n->obj, -1);
        n = gGlobalDestructorChain;
    } while (n != 0);
}

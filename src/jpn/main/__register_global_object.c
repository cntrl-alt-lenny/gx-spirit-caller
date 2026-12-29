#include "../game/destructor.h"

void __register_global_object(void *obj, void (*dtor)(void *obj), void *chain_slot) {
    DestructorNode *node = chain_slot;
    node->next = gGlobalDestructorChain;
    node->dtor = dtor;
    node->obj = obj;
    gGlobalDestructorChain = node;
}

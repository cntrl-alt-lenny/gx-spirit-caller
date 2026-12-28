#include "../game/dwc_session.h"

extern void *DwcAp_GetWorkBlock(int sel);

/* Frees one of the blocks through the caller's function, if it is allocated. block is its bit. */
void DwcAp_FreeWorkBlock(int block, void *p, int size) {
    DwcApContext *context = DwcAp_GetWorkBlock(1);

    if ((context->allocated & block) == 0) {
        return;
    }
    context->allocated = context->allocated & ~block;
    context->free(block, p, size);
}

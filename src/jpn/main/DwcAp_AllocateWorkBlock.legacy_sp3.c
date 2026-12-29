/* Return zero if the requested block's bit is already set.
 * Otherwise set it before calling the allocator. */

#include "../game/dwc_ap.h"
#include "../game/dwc_session.h"

void *DwcAp_AllocateWorkBlock(int block, int size) {
    DwcApContext *ctx = DwcAp_GetWorkBlock(1);
    if (ctx->allocated & block) {
        return 0;
    }
    ctx->allocated |= block;
    return ctx->alloc(block, size);
}

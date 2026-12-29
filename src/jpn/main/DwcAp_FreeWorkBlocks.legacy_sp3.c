#include "../game/dwc_session.h"
#include "../game/dwc_ap.h"

void DwcAp_FreeWorkBlocks(void) {
    DwcApContext *ctx = DwcAp_GetWorkBlock(1);
    if (ctx->allocated & 0x10) {
        void *p = DwcAp_GetWorkBlock(0x10);
        ctx->allocated &= ~0x10;
        ctx->free(0x10, p, 0xd18);
    }
    if (ctx->allocated & 8) {
        void *p = DwcAp_GetWorkBlock(8);
        ctx->allocated &= ~8;
        ctx->free(8, p, 0xc);
    }
    if (ctx->allocated & 4) {
        void *p = DwcAp_GetWorkBlock(4);
        ctx->allocated &= ~4;
        ctx->free(4, p, 0x58);
    }
    if (ctx->allocated & 2) {
        void *p = DwcAp_GetWorkBlock(2);
        ctx->allocated &= ~2;
        ctx->free(2, p, 0x2300);
    }
    if (ctx->allocated & 1) {
        ctx->allocated &= ~1;
        ctx->free(1, ctx, 0x18);
    }
}

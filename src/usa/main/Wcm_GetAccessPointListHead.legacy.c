/* Returns the oldest entry of the access point list: WcmAppendApList adds at the
 * tail, and this reads the head.
 * Wcm_GetAccessPointListHead: guarded accessor -> returns list head (f2270->f4) when
 * f2270!=0 && count>0xc, else 0. Style A epilogue with sub-sp, single
 * push {lr} only (no callee regs needed; WCMi_GetSystemWork is the only call,
 * base stays caller-saved) -> `.legacy.c` (mwcc 1.2/sp2p3). */

#include <nitro/wcm.h>

typedef struct {
    char         _pad[0x4];
    void        *head;            /* +0x4 */
} list_c570_t;

typedef struct {
    char          _pad[0x2270];
    list_c570_t  *list;          /* +0x2270 */
    unsigned int  count;        /* +0x2274 */
} ctx_c570_t;

void *Wcm_GetAccessPointListHead(void) {
    ctx_c570_t  *ctx = WCMi_GetSystemWork();
    list_c570_t *p = ctx->list;
    if (p != 0 && ctx->count > 0xc) {
        return p->head;
    }
    return 0;
}

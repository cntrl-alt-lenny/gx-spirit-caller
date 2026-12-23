/* WCM_GetLinkLevel: IRQ-bracketed guarded call. DisableIrq first (saved in a
 * callee reg, calls follow). result=0; if base!=0 && base->f2260==9 ->
 * result=WcmGetLinkLevel(). Style A epilogue with sub-sp, push {r4,r5,lr}
 * -> `.legacy.c` (mwcc 1.2/sp2p3). */

#include <nitro/os_irq.h>
#include <nitro/wcm.h>

typedef struct {
    char _pad[0x2260];
    int  f2260;                  /* +0x2260 */
} ctx_cf28_t;

extern int  WcmGetLinkLevel(void);

int WCM_GetLinkLevel(void) {
    int         saved = OS_DisableIrq();
    ctx_cf28_t *base = WCMi_GetSystemWork();
    int         result = 0;
    if (base != 0 && base->f2260 == 9) {
        result = WcmGetLinkLevel();
    }
    OS_RestoreIrq(saved);
    return result;
}

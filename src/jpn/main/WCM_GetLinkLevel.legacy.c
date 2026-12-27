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

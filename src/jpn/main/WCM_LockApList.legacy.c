/* WCM_LockApList: critsec — check + flag-set with toggle (sp2p3 .legacy.c). */

#include <nitro/os_irq.h>
#include <nitro/wcm.h>

typedef struct {
    char            _pad[0x226a];
    unsigned char   flag;        /* +0x226a */
} ctx_0207c7d0_t;

int WCM_LockApList(int new_val) {
    int saved = OS_DisableIrq();
    ctx_0207c7d0_t *q = WCMi_GetSystemWork();
    int prev;
    if (q == 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    if (new_val != 0) {
        prev = (q->flag != 0) ? 1 : 0;
        q->flag = 1;
    } else {
        prev = (q->flag != 0) ? 1 : 0;
        q->flag = 0;
    }
    OS_RestoreIrq(saved);
    return prev;
}

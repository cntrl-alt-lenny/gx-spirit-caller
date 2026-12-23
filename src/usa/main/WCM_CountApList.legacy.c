/* WCM_CountApList: critsec — disable, query, conditional read, restore.
 * Try natural form with single-restore-at-end + goto-skip pattern.
 */

#include <nitro/os_irq.h>
#include <nitro/wcm.h>

typedef struct {
    char            _pad[0x2270];
    int            *p;           /* +0x2270 */
    unsigned int    count;       /* +0x2274 */
} ctx_0207c86c_t;

int WCM_CountApList(void) {
    int saved = OS_DisableIrq();
    ctx_0207c86c_t *q = WCMi_GetSystemWork();
    int result = 0;
    if (q == 0) {
        OS_RestoreIrq(saved);
        return result;
    }
    {
        int *p = q->p;
        if (p != 0 && q->count > 0xc) {
            result = *p;
        }
    }
    OS_RestoreIrq(saved);
    return result;
}

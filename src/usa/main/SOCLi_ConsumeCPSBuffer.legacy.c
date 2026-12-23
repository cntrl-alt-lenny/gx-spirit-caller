/* SOCLi_ConsumeCPSBuffer: critsec — disable, conditional dispatch, restore (sp2p3 .legacy.c). */

#include <nitro/os_irq.h>

typedef struct inner_0206ccbc {
    char    _pad[0xf8];
    void   *f8;          /* +0xf8 */
} inner_0206ccbc_t;

typedef struct {
    char                _pad[0x64];
    inner_0206ccbc_t   *f64;       /* +0x64 */
} arg_0206ccbc_t;

extern void CPS_SocConsume(void *p);

void *SOCLi_ConsumeCPSBuffer(arg_0206ccbc_t *arg) {
    inner_0206ccbc_t *p = arg->f64;
    int saved = OS_DisableIrq();
    void *r = p->f8;
    if (r != 0) {
        p->f8 = 0;
        CPS_SocConsume(r);
    }
    OS_RestoreIrq(saved);
    return r;
}

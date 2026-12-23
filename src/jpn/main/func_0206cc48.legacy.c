/* func_0206cc48: critsec — disable, conditional dispatch, restore (sp2p3 .legacy.c). */

typedef struct inner_0206ccbc {
    char    _pad[0xf8];
    void   *f8;          /* +0xf8 */
} inner_0206ccbc_t;

typedef struct {
    char                _pad[0x64];
    inner_0206ccbc_t   *f64;       /* +0x64 */
} arg_0206ccbc_t;

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern void func_02070844(void *p);

void *func_0206cc48(arg_0206ccbc_t *arg) {
    inner_0206ccbc_t *p = arg->f64;
    int saved = OS_DisableIrq();
    void *r = p->f8;
    if (r != 0) {
        p->f8 = 0;
        func_02070844(r);
    }
    OS_RestoreIrq(saved);
    return r;
}

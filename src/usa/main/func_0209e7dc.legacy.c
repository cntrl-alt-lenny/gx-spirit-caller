/* func_0209e7dc: critsec — disable, query, branch-store-or-return, restore (sp2p3 .legacy.c). */

typedef struct {
    char    _pad[0xc8];
    void   *field_c8;            /* +0xc8 */
} obj_0209e8d0_t;

extern int   OS_DisableIrq(void);
extern void  OS_RestoreIrq(int saved);
extern int func_0209db98(void);
extern obj_0209e8d0_t *func_0209dbb4(void);

int func_0209e7dc(void *arg) {
    int saved = OS_DisableIrq();
    int r = func_0209db98();
    if (r != 0) {
        OS_RestoreIrq(saved);
        return r;
    }
    func_0209dbb4()->field_c8 = arg;
    OS_RestoreIrq(saved);
    return 0;
}

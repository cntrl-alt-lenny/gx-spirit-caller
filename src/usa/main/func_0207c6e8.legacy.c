/* func_0207c6e8: critsec — check + flag-set with toggle (sp2p3 .legacy.c). */

typedef struct {
    char            _pad[0x226a];
    unsigned char   flag;        /* +0x226a */
} ctx_0207c7d0_t;

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern ctx_0207c7d0_t *func_0207b450(void);

int func_0207c6e8(int new_val) {
    int saved = OS_DisableIrq();
    ctx_0207c7d0_t *q = func_0207b450();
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

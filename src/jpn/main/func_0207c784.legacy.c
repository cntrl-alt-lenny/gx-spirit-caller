/* func_0207c784: critsec — disable, query, conditional read, restore.
 * Try natural form with single-restore-at-end + goto-skip pattern.
 */

typedef struct {
    char            _pad[0x2270];
    int            *p;           /* +0x2270 */
    unsigned int    count;       /* +0x2274 */
} ctx_0207c86c_t;

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern ctx_0207c86c_t *func_0207b450(void);

int func_0207c784(void) {
    int saved = OS_DisableIrq();
    ctx_0207c86c_t *q = func_0207b450();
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

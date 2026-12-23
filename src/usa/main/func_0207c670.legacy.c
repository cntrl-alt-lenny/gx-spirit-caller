/* func_0207c670: critsec — multi-bail with offset-return (sp2p3 .legacy.c). */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern void *func_0207b450(void);
extern void *func_0207c39c(void *arg);

void *func_0207c670(void *arg) {
    int saved = OS_DisableIrq();
    if (func_0207b450() == 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    {
        void *r = func_0207c39c(arg);
        if (r == 0) {
            OS_RestoreIrq(saved);
            return 0;
        }
        OS_RestoreIrq(saved);
        return (char *)r + 0x10;
    }
}

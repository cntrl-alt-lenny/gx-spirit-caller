/* The do/while form is needed to match. */
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void func_020919a4(void *);

typedef struct Container {
    char          _pad00[0x08];
    char          sub[0x08];   /* +0x08 sub-struct passed by &  */
    void        **base;        /* +0x10 array base             */
    char          _pad14[0x18 - 0x14];
    int           index;       /* +0x18                        */
    int           count;       /* +0x1c                        */
} Container;

int func_020922a0(Container *c, void **out, int flagarg)
{
    int irq = OS_DisableIrq();
    if (c->count == 0) {
        int flag = flagarg & 1;
        void *sub = &c->sub;
        do {
            if (flag == 0) {
                OS_RestoreIrq(irq);
                return 0;
            }
            func_020919a4(sub);
        } while (c->count == 0);
    }
    if (out != 0)
        *out = c->base[c->index];
    OS_RestoreIrq(irq);
    return 1;
}

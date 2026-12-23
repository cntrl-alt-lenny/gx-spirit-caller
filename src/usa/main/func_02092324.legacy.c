extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void func_020919a4(void *);
extern void func_02091924(void *);

typedef struct Container {
    char          full[0x08];
    char          empty[0x08];
    int          *base;
    int           capacity;
    int           index;
    int           count;
} Container;

int func_02092324(Container *c, int value, int flagarg)
{
    int irq = OS_DisableIrq();
    if (c->capacity <= c->count) {
        flagarg &= 1;
        do {
            if (flagarg == 0) {
                OS_RestoreIrq(irq);
                return 0;
            }
            func_020919a4(c);
        } while (c->capacity <= c->count);
    }
    c->index = (c->index + c->capacity - 1) % c->capacity;
    c->base[c->index] = value;
    c->count = c->count + 1;
    func_02091924(c->empty);
    OS_RestoreIrq(irq);
    return 1;
}

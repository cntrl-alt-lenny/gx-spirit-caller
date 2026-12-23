/* cur has to be read before the first test to match. */
extern char data_021a62f0[];
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern void OSi_EnqueueTail(int, void *);

typedef struct Obj {
    char _pad00[0x08];
    int  f8;    /* +0x08 */
    int  fc;    /* +0x0c */
} Obj;

int func_020925a4(Obj *o)
{
    int irq = OS_DisableIrq();
    int ret;
    int cur = *(int *)(data_021a62f0 + 0x4);
    if (o->f8 == 0) {
        o->f8 = cur;
        o->fc = o->fc + 1;
        OSi_EnqueueTail(cur, o);
        ret = 1;
    } else if (o->f8 == cur) {
        o->fc = o->fc + 1;
        ret = 1;
    } else {
        ret = 0;
    }
    OS_RestoreIrq(irq);
    return ret;
}

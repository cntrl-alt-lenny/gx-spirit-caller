typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 active;
    u16 group1;
    u16 group2;
    u16 group3;
    u16 group4;
    u16 group5;
} State;

extern State *data_ov004_02293c48;
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int mask);
extern void func_02094688(const void *src, void *dst, int n);

int func_ov004_021face4(int idx)
{
    State local;
    int irq = OS_DisableIrq();
    u16 mask = 1 << idx;
    State *s = data_ov004_02293c48;

    if (!(s->active & mask)) {
        OS_RestoreIrq(irq);
        return 0;
    }
    func_02094688(s, &local, sizeof(local));
    OS_RestoreIrq(irq);
    if (local.group1 & mask) return 2;
    if (local.group2 & mask) return 3;
    if (local.group3 & mask) return 4;
    if (local.group4 & mask) return 5;
    return (local.group5 & mask) ? 6 : 1;
}

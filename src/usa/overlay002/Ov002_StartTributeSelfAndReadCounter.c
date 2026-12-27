typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short field1_5 : 5;
    unsigned short pad6 : 10;
    char pad2[4];
    unsigned short field8;
} S021f9910;

extern void func_ov002_021dea38(int, int);
extern unsigned short Ov002_GetSlotCounterBelowLimit(int player, int idx);

int Ov002_StartTributeSelfAndReadCounter(S021f9910 *p) {
    func_ov002_021dea38(p->bit0, p->field1_5);
    p->field8 = Ov002_GetSlotCounterBelowLimit(p->bit0, p->field1_5);
    return 1;
}

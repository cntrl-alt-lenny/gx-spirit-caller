typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
} Data02293c48;

extern Data02293c48 *data_ov004_02293c48;
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int irq);
extern int func_020a1c48(unsigned int x, unsigned int mode);
extern void func_020a3840(unsigned int id);

void func_ov004_021fb5b8(unsigned int id) {
    u16 mask;
    int irq;
    if (func_020a1c48(id, 1)) return;
    mask = ~(1 << id);
    irq = OS_DisableIrq();
    data_ov004_02293c48->unk2 &= mask;
    data_ov004_02293c48->unk4 &= mask;
    data_ov004_02293c48->unk6 &= mask;
    data_ov004_02293c48->unk8 &= mask;
    data_ov004_02293c48->unkA &= mask;
    data_ov004_02293c48->unkC &= mask;
    OS_RestoreIrq(irq);
    func_020a3840(id);
}

typedef struct {
    unsigned short unk_0;
    unsigned short unk_2;
    unsigned short unk_4;
    unsigned short unk_6;
    unsigned short unk_8;
    unsigned short mask;
    unsigned short unk_c;
} Ov004State;

extern Ov004State *data_ov004_02293c48;
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int irq);
extern int func_020a1c48(unsigned int x, unsigned int mode);
extern void func_020a3840(unsigned int id);
extern void func_ov004_021fae20(int value);

void func_ov004_021fb190(void) {
    unsigned short i;
    unsigned short result = 0;

    for (i = 1; i < 16; i++) {
        int bit = 1 << i;
        if (data_ov004_02293c48->mask & bit) {
            if (func_020a1c48(i, 3)) {
                result |= bit;
            } else {
                unsigned short keep = ~bit;
                int irq = OS_DisableIrq();
                data_ov004_02293c48->unk_2 &= keep;
                data_ov004_02293c48->unk_4 &= keep;
                data_ov004_02293c48->unk_6 &= keep;
                data_ov004_02293c48->unk_8 &= keep;
                data_ov004_02293c48->mask &= keep;
                data_ov004_02293c48->unk_c &= keep;
                OS_RestoreIrq(irq);
                func_020a3840(i);
            }
        }
    }
    if (result == 0) {
        func_ov004_021fae20(7);
    } else {
        func_ov004_021fae20(4);
    }
}

typedef unsigned short u16;

typedef struct {
    u16 field00;
    u16 field02;
    u16 field04;
    u16 field06;
    u16 field08;
    u16 field0a;
    u16 field0c;
} Masks;

extern Masks *data_ov004_02293c48;
extern void func_ov004_021fae20(int state);
extern void func_ov004_021fb3f0(unsigned int id);
extern void func_020a3840(unsigned int id);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);

void func_ov004_021fb304(void) {
    u16 id;
    int irq;

    func_ov004_021fae20(3);
    for (id = 1; id < 16; id++) {
        if ((data_ov004_02293c48->field02 & (1 << id)) && !(data_ov004_02293c48->field04 & (1 << id))) {
            if (!(data_ov004_02293c48->field06 & (1 << id))) {
                u16 mask = ~(1 << id);

                irq = OS_DisableIrq();
                data_ov004_02293c48->field02 &= mask;
                data_ov004_02293c48->field04 &= mask;
                data_ov004_02293c48->field06 &= mask;
                data_ov004_02293c48->field08 &= mask;
                data_ov004_02293c48->field0a &= mask;
                data_ov004_02293c48->field0c &= mask;
                OS_RestoreIrq(irq);
                func_020a3840(id);
            } else {
                func_ov004_021fb3f0(id);
            }
        }
    }
}

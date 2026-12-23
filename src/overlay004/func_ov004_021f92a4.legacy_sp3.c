typedef struct {
    char unk0[0x14];
    int unk14;
    unsigned char unk18;
} Ov004Work;

extern Ov004Work *data_ov004_02293c3c;
extern void func_ov004_021f90f8(void);
extern int func_ov004_02200b60(int a, void (*func)(void), int c, int d);

void func_ov004_021f92a4(void) {
    data_ov004_02293c3c->unk18 = 1;
    data_ov004_02293c3c->unk14 = func_ov004_02200b60(0, func_ov004_021f90f8, 0, 0x78);
}

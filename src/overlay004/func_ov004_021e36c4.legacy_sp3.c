typedef struct {
    unsigned char pad0[0xc];
    void *unkc;
    unsigned char pad10[0x9];
    unsigned char unk19;
} Ov004Data02293ac8;

extern Ov004Data02293ac8 *data_ov004_02293ac8;

extern void func_ov004_02200acc(void *obj, void (*callback)(void *));
extern void func_ov004_021e32b0(void *arg);

void func_ov004_021e36c4(void) {
    data_ov004_02293ac8->unk19 = 1;
    func_ov004_02200acc(data_ov004_02293ac8->unkc, func_ov004_021e32b0);
}

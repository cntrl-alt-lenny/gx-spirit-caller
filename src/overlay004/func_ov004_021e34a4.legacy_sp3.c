typedef struct {
    unsigned char pad0[0x14];
    unsigned short unk14;
    signed char unk16;
} Ov004Data02293ac8;

extern Ov004Data02293ac8 *data_ov004_02293ac8;

extern void func_ov004_02200acc(void *obj, void (*callback)(void *));
extern void func_ov004_021e3314(void *arg);

void func_ov004_021e34a4(void *obj) {
    data_ov004_02293ac8->unk16 = -1;
    data_ov004_02293ac8->unk14++;
    if (data_ov004_02293ac8->unk14 < 4) {
        return;
    }
    data_ov004_02293ac8->unk14 = 0;
    func_ov004_02200acc(obj, func_ov004_021e3314);
}

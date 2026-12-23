typedef struct {
    char pad0[0x18];
    unsigned char unk18;
} Obj02293ac8;

extern Obj02293ac8 *data_ov004_02293ac8;

void func_ov004_021e3638(void) {
    data_ov004_02293ac8->unk18 = 0;
}

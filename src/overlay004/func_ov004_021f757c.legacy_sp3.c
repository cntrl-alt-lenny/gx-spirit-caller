typedef struct {
    unsigned char pad[0x1c];
    unsigned char unk1c;
    unsigned char unk1d;
} Ov004Data;

extern Ov004Data *data_ov004_02293c28;

void func_ov004_021f757c(int mode) {
    data_ov004_02293c28->unk1c = mode;
    data_ov004_02293c28->unk1d = mode == 2 ? 4 : 6;
}

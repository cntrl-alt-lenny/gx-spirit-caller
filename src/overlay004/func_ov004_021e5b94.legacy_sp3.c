typedef struct {
    unsigned char pad000[0x123];
    unsigned char unk123;
} Ov004Work;

extern Ov004Work *data_ov004_02293b1c;

void func_ov004_021e5b94(unsigned char value) {
    data_ov004_02293b1c->unk123 = value;
}

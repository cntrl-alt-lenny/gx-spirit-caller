typedef struct {
    unsigned char pad_00[0x1e];
    unsigned char unk_1e;
} Ov004Work;

extern Ov004Work *data_ov004_02293c28;

void func_ov004_021f78c8(void) {
    data_ov004_02293c28->unk_1e = 0;
}

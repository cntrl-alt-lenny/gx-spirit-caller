typedef struct {
    char unk_0000[0x1370];
    int unk_1370;
} Ov004Work;

extern Ov004Work *data_ov004_02293c40;

void func_ov004_021f9d40(int value) {
    data_ov004_02293c40->unk_1370 = value;
}

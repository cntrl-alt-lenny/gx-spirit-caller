typedef struct {
    char unk_00[0x40];
    int unk_40;
} Work_021fc2ac;

extern Work_021fc2ac *data_ov004_02293c68;

int func_ov004_021fc2ac(void) {
    return data_ov004_02293c68->unk_40;
}

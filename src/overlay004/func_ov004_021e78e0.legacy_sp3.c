typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
} Data_ov004_02293b40;

extern Data_ov004_02293b40 data_ov004_02293b40;

void func_ov004_021e78e0(int *out1, int *out2) {
    if (out1 != 0) {
        *out1 = data_ov004_02293b40.unk_08;
    }
    if (out2 != 0) {
        *out2 = data_ov004_02293b40.unk_0c;
    }
}

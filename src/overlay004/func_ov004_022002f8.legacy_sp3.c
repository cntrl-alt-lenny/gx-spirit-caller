typedef struct {
    unsigned char unk_0[8];
} Entry;

extern Entry (*data_ov004_02293cb0)[128];

Entry *func_ov004_022002f8(int row, int col) {
    return &data_ov004_02293cb0[row][col];
}

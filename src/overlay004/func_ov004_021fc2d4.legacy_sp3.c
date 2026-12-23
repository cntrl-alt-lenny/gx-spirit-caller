typedef struct {
    int unk_0;
    int unk_4;
    int unk_8;
} Ov004State;

extern Ov004State *data_ov004_02293c68;

void func_ov004_021fc2d4(int value) {
    data_ov004_02293c68->unk_8 = value;
}

typedef struct {
    char pad_00[0x4c];
    int unk_4c;
} Ov004Work;

extern Ov004Work *data_ov004_02293c68;

void func_ov004_021fbba8(int value)
{
    data_ov004_02293c68->unk_4c = value;
}

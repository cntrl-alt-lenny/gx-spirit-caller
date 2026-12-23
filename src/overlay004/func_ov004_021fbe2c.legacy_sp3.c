typedef unsigned short u16;

struct Work {
    int unk_0;
    u16 unk_4;
    char pad_6[0x48 - 0x6];
    int unk_48;
    int unk_4c;
    u16 unk_50;
    u16 unk_52;
    int unk_54;
    char pad_58[0x12a0 - 0x58];
    int unk_12a0;
    int unk_12a4;
};

extern struct Work *data_ov004_02293c68;
extern int func_ov004_021fbda8(void);

int func_ov004_021fbe2c(void)
{
    data_ov004_02293c68->unk_12a4 = 0;
    data_ov004_02293c68->unk_12a0 = 0;
    data_ov004_02293c68->unk_48 = 0;
    data_ov004_02293c68->unk_50 = 0;
    data_ov004_02293c68->unk_52 = 1;
    data_ov004_02293c68->unk_54 = 0;
    data_ov004_02293c68->unk_0 = 0;
    data_ov004_02293c68->unk_4 = 0;
    data_ov004_02293c68->unk_4c = 0;
    return func_ov004_021fbda8() != 0;
}

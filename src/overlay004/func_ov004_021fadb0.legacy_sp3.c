typedef unsigned short u16;

extern u16 *data_ov004_02293c48;
extern u16 *data_ov004_02293c4c[];

u16 func_ov004_021fadb0(int index)
{
    u16 *base = data_ov004_02293c48;

    data_ov004_02293c4c[0] = base + 1;
    data_ov004_02293c4c[1] = base + 2;
    data_ov004_02293c4c[2] = base + 3;
    data_ov004_02293c4c[3] = base + 4;
    data_ov004_02293c4c[4] = base + 5;
    data_ov004_02293c4c[5] = base + 6;
    return *data_ov004_02293c4c[index];
}

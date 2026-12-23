typedef unsigned char u8;
typedef unsigned short u16;

extern u16 data_021a6224[];

void GX_InitGXState(void)
{
    data_021a6224[0] = 0;
    data_021a6224[1] = 0;
    data_021a6224[2] = 0;
    data_021a6224[3] = 0;
    data_021a6224[4] = 0;
    data_021a6224[5] = 0;
    data_021a6224[6] = 0;
    data_021a6224[7] = 0;
    data_021a6224[8] = 0;
    data_021a6224[9] = 0;
    data_021a6224[10] = 0;
    data_021a6224[11] = 0;
    data_021a6224[12] = 0;
    *(int *)0x04000240 = 0;
    *(u8 *)0x04000244 = 0;
    *(u8 *)0x04000245 = 0;
    *(u8 *)0x04000246 = 0;
    *(u16 *)0x04000248 = 0;
}

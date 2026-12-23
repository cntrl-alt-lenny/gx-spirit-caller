typedef unsigned char u8;
typedef unsigned short u16;

extern u16 data_021a6304[];

void GX_InitGXState(void)
{
    data_021a6304[0] = 0;
    data_021a6304[1] = 0;
    data_021a6304[2] = 0;
    data_021a6304[3] = 0;
    data_021a6304[4] = 0;
    data_021a6304[5] = 0;
    data_021a6304[6] = 0;
    data_021a6304[7] = 0;
    data_021a6304[8] = 0;
    data_021a6304[9] = 0;
    data_021a6304[10] = 0;
    data_021a6304[11] = 0;
    data_021a6304[12] = 0;
    *(int *)0x04000240 = 0;
    *(u8 *)0x04000244 = 0;
    *(u8 *)0x04000245 = 0;
    *(u8 *)0x04000246 = 0;
    *(u16 *)0x04000248 = 0;
}

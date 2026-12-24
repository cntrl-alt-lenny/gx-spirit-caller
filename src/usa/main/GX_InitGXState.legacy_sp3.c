typedef unsigned char u8;
typedef unsigned short u16;

extern u16 gVramBankState[];

void GX_InitGXState(void)
{
    gVramBankState[0] = 0;
    gVramBankState[1] = 0;
    gVramBankState[2] = 0;
    gVramBankState[3] = 0;
    gVramBankState[4] = 0;
    gVramBankState[5] = 0;
    gVramBankState[6] = 0;
    gVramBankState[7] = 0;
    gVramBankState[8] = 0;
    gVramBankState[9] = 0;
    gVramBankState[10] = 0;
    gVramBankState[11] = 0;
    gVramBankState[12] = 0;
    *(int *)0x04000240 = 0;
    *(u8 *)0x04000244 = 0;
    *(u8 *)0x04000245 = 0;
    *(u8 *)0x04000246 = 0;
    *(u16 *)0x04000248 = 0;
}

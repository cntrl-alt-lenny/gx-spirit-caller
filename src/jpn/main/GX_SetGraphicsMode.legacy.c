typedef unsigned short u16;
typedef unsigned int u32;
extern u16 data_021023b8;
extern u16 data_021a6220;

void GX_SetGraphicsMode(u32 a, u32 b, u32 c)
{
    u16 flag = data_021023b8;
    u32 v = *(u32 *)0x04000000;
    data_021a6220 = a;
    if (flag == 0) {
        a = 0;
    }
    *(u32 *)0x04000000 = (v & 0xfff0fff0) | (a << 16) | b | (c << 3);
    if (data_021a6220 == 0) {
        data_021023b8 = 0;
    }
}

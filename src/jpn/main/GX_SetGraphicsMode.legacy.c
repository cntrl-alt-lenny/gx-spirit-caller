typedef unsigned short u16;
typedef unsigned int u32;
extern u16 data_021023b8;
extern u16 data_021a6220;

void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d) {
    u16 flag = data_021023b8;
    u32 v = *(u32 *)0x04000000;
    data_021a6220 = displayMode;
    if (flag == 0) {
        displayMode = 0;
    }
    *(u32 *)0x04000000 = (v & 0xfff0fff0) | (displayMode << 16) | bgMode | (bg0Is3d << 3);
    if (data_021a6220 == 0) {
        data_021023b8 = 0;
    }
}

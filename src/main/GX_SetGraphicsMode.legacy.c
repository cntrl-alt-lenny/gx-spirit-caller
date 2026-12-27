typedef unsigned short u16;
typedef unsigned int u32;
extern u16 data_02102498;
extern u16 data_021a6300;

void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d) {
    u16 flag = data_02102498;
    u32 v = *(u32 *)0x04000000;
    data_021a6300 = displayMode;
    if (flag == 0) {
        displayMode = 0;
    }
    *(u32 *)0x04000000 = (v & 0xfff0fff0) | (displayMode << 16) | bgMode | (bg0Is3d << 3);
    if (data_021a6300 == 0) {
        data_02102498 = 0;
    }
}

typedef unsigned short u16;
typedef unsigned int u32;

int G2_GetBG0CharPtr(void) {
    int screen = (*(volatile u16 *)0x04000008 & 0x3c) >> 2;
    int base = ((*(volatile u32 *)0x04000000 & 0x07000000) >> 24) << 16;
    return 0x06000000 + base + (screen << 14);
}

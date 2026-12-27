typedef unsigned short u16;
typedef unsigned int u32;

void G3X_SetClearColor(int colour, int alpha, short depth, int polygonId, int fog) {
    int v = colour | (alpha << 16) | (polygonId << 24);
    if (fog != 0) {
        v |= 0x8000;
    }
    *(volatile u32 *)0x04000350 = v;
    *(volatile short *)0x04000354 = depth;
}

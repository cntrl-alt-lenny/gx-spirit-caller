/* Bit zero of the final byte selects the 24-bit size in the same word. */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 v : 24;
    u32 hi8 : 8;
} W;

u32 FSi_GetOverlayBinarySize(u8 *overlay) {
    if (overlay[0x1f] & 1) {
        W *w = (W *)(overlay + 0x1c);
        return w->v;
    }
    return *(u32 *)(overlay + 0x8);
}

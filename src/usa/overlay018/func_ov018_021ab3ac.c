/* Ov018_LoadTitleBackgrounds: reset the two scroll registers (clear the low nibble of
 * BG2 H-offset on both displays) and re-seed the two cell layers via
 * Ov018_LoadBackground. Returns 1.
 */

extern char gOv018_Allocator[];
extern void GXx_SetMasterBrightness_(int reg, int val);
extern void Ov018_LoadBackground(int a, int b, int c, int d);

int Ov018_LoadTitleBackgrounds(void) {
    *(int *)(gOv018_Allocator + 0x50) = 0x1e000;
    *(int *)(gOv018_Allocator + 0x54) = 0x1e000;
    GXx_SetMasterBrightness_(0x400006c, ~0xf);
    GXx_SetMasterBrightness_(0x400106c, ~0xf);
    Ov018_LoadBackground(6, 3, 1, 1);
    Ov018_LoadBackground(7, 8, 1, 1);
    return 1;
}

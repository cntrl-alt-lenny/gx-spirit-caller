/* Ov018_FadeOutTitle: drive the screen-fade countdown. Each call bleeds the
 * timer at snd+0x54 by 0x1000; once it underflows, clamp the level at st+0xc to
 * 0. Push the current blend factor (-(level<<4) / step) to both BLDY registers.
 * When the level reaches 0, reset the fade state (level/step 0, reload 0xe),
 * force both BLDY to -0x10, clear the mosaic nibble of both DISPCNTs, zero the
 * timer pair, and report done (1); otherwise report still-fading (0).
 */

extern char gOv018_Allocator[];
extern char gOv018_Title[];
extern int _s32_div_f(int num, int den);
extern void GXx_SetMasterBrightness_(int reg, int val);

int Ov018_FadeOutTitle(void) {
    char *st = gOv018_Title;
    int t;
    int v;

    t = *(int *)(gOv018_Allocator + 0x54) - 0x1000;
    *(int *)(gOv018_Allocator + 0x54) = t;
    if (t < 0) {
        *(int *)(st + 0xc) = 0;
    }
    v = -0x10 - _s32_div_f(-(*(int *)(st + 0xc) << 4), *(int *)(st + 0x8));
    GXx_SetMasterBrightness_(0x400006c, v);
    GXx_SetMasterBrightness_(0x400106c, v);
    if (*(int *)(st + 0xc) != 0) {
        return 0;
    }
    *(int *)(st + 0xc) = 0;
    *(int *)(st + 0x8) = 0;
    *(int *)(st + 0x0) = 0xe;
    GXx_SetMasterBrightness_(0x400006c, -0x10);
    GXx_SetMasterBrightness_(0x400106c, -0x10);
    *(int *)0x4000000 &= ~0x1f00;
    *(int *)0x4001000 &= ~0x1f00;
    *(int *)(gOv018_Allocator + 0x50) = 0;
    *(int *)(gOv018_Allocator + 0x54) = 0;
    return 1;
}

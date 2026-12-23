/* Ov018_LoadSpriteGraphics: draw the two-layer label for slot a0 (mode-indexed). For
 * each of the two layers, look up its cell config in the [mode][a0] table
 * (row stride 0x20, element 0x10), build the sprite via func_0201ed58 /
 * func_0201ed90, blit it through NNS_G2dLoadImage1DMapping / NNS_G2dLoadPalette with the shared
 * palette, then free the handle.
 */

extern int Ov018_GetSpriteLanguage(int a0);
extern int func_0201ed58(int *out, int cfg);
extern int func_0201ed90(int *out, int cfg);
extern void NNS_G2dLoadImage1DMapping(int s, int b, int c, void *d);
extern void NNS_G2dLoadPalette(int s, int b, int c, void *d);
extern void Task_Invoke(int h);
extern char gOv018_SpriteNcgrFiles[];
extern char gOv018_ImageProxy[];
extern char gOv018_SpriteNclrFiles[];
extern char gOv018_PaletteProxy[];

void Ov018_LoadSpriteGraphics(int a0, int a1, int a2, int a3) {
    int s1;
    int s0;
    int mode = Ov018_GetSpriteLanguage(a0);
    int h1;
    int h2;
    h1 = func_0201ed58(&s1, *(int *)(gOv018_SpriteNcgrFiles + mode * 0x20 + a0 * 0x10));
    NNS_G2dLoadImage1DMapping(s1, a2, a1, gOv018_ImageProxy);
    Task_Invoke(h1);
    h2 = func_0201ed90(&s0, *(int *)(gOv018_SpriteNclrFiles + mode * 0x20 + a0 * 0x10));
    NNS_G2dLoadPalette(s0, a3, a1, gOv018_PaletteProxy);
    Task_Invoke(h2);
}

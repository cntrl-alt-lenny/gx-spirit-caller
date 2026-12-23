/* Ov018_LoadSpriteBanks: compute the two layout metrics for cell a0 (per the
 * current mode from Ov018_GetSpriteLanguage) into *out1/*out2, via the per-mode
 * params at data_ad7a0/ad7a4[mode*0x20 + a0*0x10].
 */

extern char gOv018_SpriteNanrFiles[];
extern char data_ov018_021ad6c4[];
extern int Ov018_GetSpriteLanguage(int sel);
extern int func_0201ed20(int a, int b);
extern int func_0201ece8(int a, int b);

void Ov018_LoadSpriteBanks(int a0, int *out1, int *out2, int a3, int a4) {
    int mode = Ov018_GetSpriteLanguage(a0);
    *out1 = func_0201ed20(a3, *(int *)(gOv018_SpriteNanrFiles + mode * 0x20 + a0 * 0x10));
    *out2 = func_0201ece8(a4, *(int *)(data_ov018_021ad6c4 + mode * 0x20 + a0 * 0x10));
}

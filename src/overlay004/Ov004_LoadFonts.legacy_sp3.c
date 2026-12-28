#include "ov004_wifi.h"

extern char *gOv004_FontPaths[];
extern void NNS_G2dFontInitUTF16(G2dFont *font, void *data);

void Ov004_LoadFonts(void) {
    TextWork *work;
    int i;

    work = Ov004_AllocMemory(sizeof(TextWork), 4);
    gOv004_Text = work;
    gOv004_Text->pool = Ov004_CreateFilledPool(32, work->spriteCanvases, sizeof(UiCanvas));
    for (i = 0; i < 2; i++) {
        gOv004_Text->fontFiles[i] = Ov004_LoadFile(gOv004_FontPaths[i], 0, 4);
        NNS_G2dFontInitUTF16(&gOv004_Text->fonts[i], gOv004_Text->fontFiles[i]);
    }
}

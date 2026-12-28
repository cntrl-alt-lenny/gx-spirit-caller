#include "game/text_canvas.h"

struct G2dBinaryFile;

extern int NNSi_G2dGetUnpackedFont(struct G2dBinaryFile *file, G2dFontInfo **out);
extern unsigned short NNSi_G2dSplitCharUTF16(const char **pp);

void NNS_G2dFontInitUTF16(G2dFont *font, void *data) {
    int sel;

    font->oldFormat = (unsigned short)(NNSi_G2dGetUnpackedFont(data, &font->info) - 1);
    if (font->oldFormat != 0) {
        sel = 2;
    } else {
        sel = 3;
    }
    font->unitSize = (unsigned short)sel;
    font->next = NNSi_G2dSplitCharUTF16;
}

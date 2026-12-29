#include "../game/cell_animation.h"

typedef unsigned short u16;
typedef unsigned int u32;
#include "game/g2d_binary_file.h"
#include "game/font_ranges.h"
#include "game/text_canvas.h"

union FontBlockData {
    G2dFontInfo info;
    G2dWidthRange widths;
    G2dGlyphRange glyphs;
};
struct FontBlock {
    G2dBlockHeader header;
    union FontBlockData body;
};

void NNSi_G2dUnpackNFT(struct G2dBinaryFile *f) {
    struct FontBlock *b;
    int i = 0;

    b = (struct FontBlock *)((char *)f + f->blockOff);
    for (; i < f->blockCount; i++) {
        union FontBlockData *p;

        switch (b->header.tag) {
        case 0x46494e46:
            p = &b->body;
            p->info.cells = (void *)((u32)p->info.cells + (u32)f);
            if (p->info.widths != 0) {
                p->info.widths = (void *)((u32)p->info.widths + (u32)f);
            }
            if (p->info.glyphs != 0) {
                p->info.glyphs = (void *)((u32)p->info.glyphs + (u32)f);
            }
            break;
        case 0x43574448:
            p = &b->body;
            if (p->widths.next != 0) {
                p->widths.next = (void *)((u32)p->widths.next + (u32)f);
            }
            break;
        case 0x434d4150:
            p = &b->body;
            if (p->glyphs.next != 0) {
                p->glyphs.next = (void *)((u32)p->glyphs.next + (u32)f);
            }
            break;
        case 0x43474c50:
            break;
        }
        b = (struct FontBlock *)((char *)b + b->header.size);
    }
}

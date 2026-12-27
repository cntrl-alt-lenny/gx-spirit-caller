#include "../game/ov002_field.h"
#include "../game/ov002_view.h"
#include <nnsys/g2d.h>

typedef struct { unsigned int attr; unsigned short tile, pad; } Sprite;
typedef struct { int pad; unsigned int unused:3, flags:2, rest:27; } State;
extern State gSave;
extern int data_ov002_022cd65c[];
extern int data_ov002_022ca280[];
extern char data_ov002_022d0eb8[];
extern void Ov002_DrawBoardCard(Ov002BoardCard *card);

static inline void position(Sprite *s, int x, int y) {
    unsigned int flags = gSave.flags;

    if (flags & 1) {
        x -= 24;
    }
    if (flags & 2) {
        y -= 16;
    }
    s->attr = (s->attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
}

static inline unsigned int has_prev(Ov002HandView *hand) {
    int result;

    if (hand->first > 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

static inline unsigned int has_next(Ov002HandView *hand) {
    int result;

    if (hand->first < hand->count - HAND_WINDOW) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

void Ov002_DrawHand(Ov002HandView *hand) {
    int i;
    Ov002BoardCard *card = hand->cards;
    Sprite s;

    for (i = 0; i < HAND_WINDOW; i++, card++) {
        Ov002_DrawBoardCard(card);
    }
    s.attr = 0x8000a000;
    s.tile = 0x1800;
    if (has_prev(hand)) {
        int x, y;
        y = data_ov002_022ca280[hand->player == (data_ov002_022cd65c[1] ^ 1)] - 16;
        if (hand->player == (data_ov002_022cd65c[1] ^ 1)) {
            x = 230;
            s.attr &= 0xc1fffcff;
        } else {
            x = 34;
            s.attr = (s.attr & 0xc1fffcff) | 0x10000000;
        }
        position(&s, x, y);
        s.tile = (s.tile & 0xfffffc00) | (((hand->unkB8 == -1) * 512 + 1024) / 128);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &s, 1);
    }
    if (has_next(hand)) {
        int x, y;
        y = data_ov002_022ca280[hand->player == (data_ov002_022cd65c[1] ^ 1)] - 16;
        if (hand->player == (data_ov002_022cd65c[1] ^ 1)) {
            x = 34;
            s.attr = (s.attr & 0xc1fffcff) | 0x10000000;
        } else {
            x = 230;
            s.attr &= 0xc1fffcff;
        }
        position(&s, x, y);
        s.tile = (s.tile & 0xfffffc00) | (((hand->unkB8 == 1) * 512 + 1024) / 128);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8, &s, 1);
    }
    hand->unkB8 = 0;
}

#include "../game/ov002_markers.h"

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct { u32 pad0; u32 side; } SideData;
typedef struct { u8 pad[0x38]; u32 flags; } FlagData;

typedef struct { Ov002PileView slots[4]; } PileRow;

extern SideData data_ov002_022cd65c;
extern FlagData gSharedState;

extern void Ov002_DrawHand(void *hand);
extern void Ov002_DrawPile(void *pile);
extern void Ov002_DrawBoardCard(void *card);

void Ov002_DrawAllBoardCards(u8 *self) {
    int i, j;
    PileRow *piles;
    int k;
    Ov002HandView *hand;
    Ov002BoardCard *extra;
    Ov002BoardCard *field;

    hand = (Ov002HandView *)(self + 0x3e0);
    for (i = 0; i < 2; i++) {
        Ov002_DrawHand(hand);
        hand++;
    }
    for (k = 0; k < 2; k++) {
        piles = (PileRow *)(self + 0x280) + (data_ov002_022cd65c.side ^ k);
        for (j = 0; j < 4; j++) {
            Ov002_DrawPile(&piles->slots[j]);
        }
    }
    extra = (Ov002BoardCard *)(self + 0x1b8);
    for (i = 0; i < 2; i++) {
        if (gSharedState.flags & 8) {
            for (j = 0; j < 5; j++) {
                Ov002_DrawBoardCard(&extra[j]);
            }
        }
        j = 0;
        field = (Ov002BoardCard *)self;
        for (; j <= 10; j++) {
            Ov002_DrawBoardCard(field);
            field++;
        }
        extra += 5;
        extra = (Ov002BoardCard *)((u8 *)extra + 0);
        self += 0xdc;
    }
}

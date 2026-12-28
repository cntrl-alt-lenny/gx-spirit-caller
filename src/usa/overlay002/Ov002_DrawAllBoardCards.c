#include "../game/ov002_board.h"
#include "../game/ov002_turn.h"

typedef struct { u8 pad[0x38]; u32 flags; } FlagData;

extern FlagData gSharedState;

extern void Ov002_DrawHand(Ov002HandView *hand);
extern void Ov002_DrawPile(Ov002PileView *pile);
extern void Ov002_DrawBoardCard(Ov002BoardCard *card);

/* Draws the hands, the piles (local player's first) and the cards on the field. */
void Ov002_DrawAllBoardCards(Ov002BoardEntries *entries) {
    int i, j;
    Ov002PileView *piles;
    int k;
    Ov002HandView *hand;
    Ov002BoardCard *extra;
    Ov002BoardCard *field;

    hand = entries->hands;
    for (i = 0; i < 2; i++) {
        Ov002_DrawHand(hand);
        hand++;
    }
    for (k = 0; k < 2; k++) {
        piles = entries->piles[DUEL_INFO.localPlayer ^ k];
        for (j = 0; j < 4; j++) {
            Ov002_DrawPile(&piles[j]);
        }
    }
    extra = entries->extra[0];
    for (i = 0; i < 2; i++) {
        if (gSharedState.flags & 8) {
            for (j = 0; j < 5; j++) {
                Ov002_DrawBoardCard(&extra[j]);
            }
        }
        j = 0;
        field = entries->field[0];
        for (; j <= 10; j++) {
            Ov002_DrawBoardCard(field);
            field++;
        }
        extra += 5;
        entries = (Ov002BoardEntries *)((u8 *)entries + sizeof(entries->field[0]));
    }
}

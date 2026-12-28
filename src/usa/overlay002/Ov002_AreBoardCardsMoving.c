#include "../game/ov002_board.h"
#include "../game/ov002_field.h"

extern int Ov002_IsHandAnimating(Ov002HandView *hand);
extern int Ov002_GetCardAnimationDelay(Ov002BoardCard *card);
extern int Ov002_IsPileAnimating(Ov002PileView *pile);

/* Use one byte pointer for both the hands and the cards to keep the register order. */
int Ov002_AreBoardCardsMoving(Ov002BoardEntries *board) {
    char *field = (char *)board;
    int player, area;
    char *entry = field + 0x3e0;
    char *extra;
    Ov002PileView *piles;

    for (player = 0; player < 2; player++, entry += (int)sizeof(Ov002HandView)) {
        if (Ov002_IsHandAnimating((Ov002HandView *)entry)) {
            return 1;
        }
    }
    extra = field + 0x1b8;
    piles = (Ov002PileView *)(field + 0x280);
    for (player = 0; player < 2; player++, extra += 0x64, field += 0xdc, piles += 4) {
        area = 0;
        entry = extra;
        for (; area < 5; area++, entry += (int)sizeof(Ov002BoardCard)) {
            if (Ov002_GetCardAnimationDelay((Ov002BoardCard *)entry)) {
                return 1;
            }
        }
        area = 0;
        entry = field;
        for (; area <= FIELD_SLOT; area++, entry += (int)sizeof(Ov002BoardCard)) {
            if (Ov002_GetCardAnimationDelay((Ov002BoardCard *)entry)) {
                return 1;
            }
        }
        for (area = EXTRA_DECK; area <= REMOVED; area++) {
            if (Ov002_IsPileAnimating(&piles[area - EXTRA_DECK])) {
                return 1;
            }
        }
    }
    return 0;
}

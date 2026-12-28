struct Ov002BoardView;
#include "../game/ov002_board_copy.h"
#include "../game/ov002_field.h"
#include "../game/ov002_view.h"

extern int Card_IsToken(int id);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index);
extern void Ov002_AddCardToHandView(Ov002HandView *hand, Ov002BoardCard *src);
extern void Ov002_RemoveCardFromHandView(Ov002HandView *hand, int index);
extern void Ov002_AddCardToPileView(Ov002PileView *pile, Ov002BoardCard *src, int onTop);
extern void Ov002_RemoveCardFromPileView(Ov002PileView *pile);
extern void Ov002_SetBoardCursor(struct Ov002BoardMarkers *board, int player, int area, int index);

void Ov002_MoveBoardCard(Ov002BoardMarkers *board, int cardId, Ov002BoardLocation *src,
        Ov002BoardLocation *dst) {
    int moveCursor;
    Ov002BoardCard *card;

    card = Ov002_FetchBoardCardEntry(&board->entries, src->player, src->area, src->index);
    if (card == 0 || card->active == 0) {
        return;
    }
    card->cardId = cardId;
    card->location = *dst;
    card->moveTicks = CARD_MOVE_TICKS;
    moveCursor = 0;
    switch (dst->area) {
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        if (Card_IsToken(cardId) == 0) {
            int belowTop = 0;
            if (dst->area == DECK && dst->index != 0) {
                belowTop = 1;
            }
            Ov002_AddCardToPileView(&board->entries.piles[dst->player][dst->area - EXTRA_DECK], card,
                    !belowTop);
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        break;
    case HAND:
        if (Card_IsToken(cardId) == 0) {
            Ov002_AddCardToHandView(&board->entries.hands[dst->player], (Ov002BoardCard *)card);
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        break;
    case 16:
        break;
    default: {
        int slot = dst->area + dst->index;
        moveCursor = 1;
        if (slot <= FIELD_SLOT) {
            Ov002BoardCard *destination = &board->entries.field[dst->player][slot];
            CopyBoardCard(destination, card);
            Sound_PlayEffect(0x33, -1, 0, 1);
        } else {
            Ov002BoardCard *destination = &board->entries.extra[dst->player][dst->area];
            CopyBoardCard(destination, card);
        }
        break;
    }
    }
    switch (src->area) {
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        Ov002_RemoveCardFromPileView(&board->entries.piles[src->player][src->area - EXTRA_DECK]);
        break;
    case HAND:
        Ov002_RemoveCardFromHandView(&board->entries.hands[src->player], src->index);
        if (moveCursor == 0 && src->index != 0 && src->index >= board->entries.hands[src->player].count) {
            Ov002_SetBoardCursor(board, src->player, HAND, src->index - 1);
        }
        break;
    default:
        card->active = 0;
        break;
    }
    if (moveCursor) {
        Ov002_SetBoardCursor(board, dst->player, dst->area, dst->index);
    }
}

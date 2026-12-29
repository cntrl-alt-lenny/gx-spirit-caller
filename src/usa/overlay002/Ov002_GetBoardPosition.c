struct Ov002PileView;
#include "../game/ov002_board.h"
#include "../game/ov002_field.h"

#include "../game/ov002_duel_tables.h"

typedef Ov002PilePoint Point;
typedef struct {
    int pad;
    unsigned int low : 3;
    unsigned int offset : 2;
    unsigned int rest : 27;
} Flags;
extern Flags gSave;
extern int gOv002_DuelInfo[];
extern const int gOv002_FieldRowStartX[];
extern const int gOv002_SlotBaseY[];
extern void Ov002_GetPileBasePosition(Ov002PilePoint *out, int player, int area);
extern void Ov002_GetPileTopPosition(Point *out, struct Ov002PileView *pile);
extern void Ov002_GetHandCardPosition(Point *out, Ov002HandView *hand, int index);

void Ov002_GetBoardPosition(Point *out, Ov002BoardEntries *board, int player, int area, int index) {
    Point point;
    int other = gOv002_DuelInfo[1] ^ 1;
    int isOpponent = player == other;
    int twiceOpponent = isOpponent * 2;
    int direction = 1 - twiceOpponent;
    unsigned int flags;
    int slot;

    switch (area) {
    case FIELD_SLOT:
        Ov002_GetPileBasePosition(out, player, area);
        return;
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        Ov002_GetPileTopPosition(out, area < EXTRA_DECK ? 0 : &board->piles[player][area -
                EXTRA_DECK]);
        return;
    case HAND:
        Ov002_GetHandCardPosition(out, &board->hands[player], index);
        return;
    }
    slot = area + index;
    if (slot < FIELD_SLOT) {
        int rowSide = player == other;
        point.x = gOv002_FieldRowStartX[rowSide] + (slot % MONSTER_SLOTS) * (direction * 28);
        point.y = gOv002_SlotBaseY[rowSide] + (slot / MONSTER_SLOTS) * (direction * 29);
    } else if (area <= LAST_MONSTER_SLOT) {
        int rowSide = player == other;
        point.x = gOv002_FieldRowStartX[rowSide] + (area % MONSTER_SLOTS) * (direction * 28);
        point.y = gOv002_SlotBaseY[rowSide];
    } else {
        point.x = 140;
        point.y = 104;
    }
    flags = gSave.offset;
    if (flags & 1) {
        point.x -= 24;
    }
    if (flags & 2) {
        point.y -= 16;
    }
    *out = point;
}

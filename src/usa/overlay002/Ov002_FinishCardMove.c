#include "../game/ov002_view.h"

extern struct { char pad[0x20]; int dirty; } gOv002_CardInfo;
/* gOv002_BoardView from offset 0x500 on; the relations are those of Ov002BoardMarkers. */
extern struct { char pad[0xec]; u16 relations[2][11]; } data_ov002_022d1830;
extern Ov002BoardView gOv002_BoardView;

/* End the movement of a card, and have the board work out its marks again: the relations between
 * slots, the unusable zones (unk618) and the monsters that can attack. */
void Ov002_FinishCardMove(Ov002BoardCard *card) {
    card->moveTicks = 0;
    gOv002_CardInfo.dirty = 1;
    data_ov002_022d1830.relations[0][0] = 0xffff;
    gOv002_BoardView.unk618 = -1;
    gOv002_BoardView.attackerMask = -1;
}

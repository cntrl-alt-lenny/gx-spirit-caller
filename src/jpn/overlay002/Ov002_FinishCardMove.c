#include "../game/ov002_board_selection.h"
#include "../game/ov002_card_info.h"
#include "../game/ov002_view.h"

/* End the movement of a card, and have the board work out its marks again: the relations between
 * slots, the unusable zones and the monsters that can attack. */
void Ov002_FinishCardMove(Ov002BoardCard *card) {
    card->moveTicks = 0;
    gOv002_CardInfo.dirty = 1;
    gOv002_BoardView_MarkersBase.relations[0][0] = 0xffff;
    gOv002_BoardView.unusable = -1;
    gOv002_BoardView.attackerMask = -1;
}

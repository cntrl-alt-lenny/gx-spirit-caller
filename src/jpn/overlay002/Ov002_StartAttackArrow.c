#include "../game/ov002_view.h"
#include "../game/scene2d.h"

struct SoundEntry;

void Ov002_StartAttackArrow(Ov002BoardView *board, int target, int targetSlot) {
    board->arrowState = ARROW_LAUNCH;
    board->target = target;
    board->targetSlot = targetSlot;
    Sound_PlayEffect(0x31, -1, 0, 1);
}

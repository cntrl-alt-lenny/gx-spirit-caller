#include "../game/ov002_view.h"

struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

void Ov002_StartAttackArrow(Ov002BoardView *board, int target, int targetSlot) {
    board->arrowState = ARROW_LAUNCH;
    board->target = target;
    board->targetSlot = targetSlot;
    Sound_PlayEffect(0x31, -1, 0, 1);
}

#include "../game/ov002_board.h"

void Ov002_ClearSpriteEffectSlot(Ov002SpriteEffect *slot) {
    slot->script = 0;
    slot->effectId = 0;
}

#include "../game/ov002_board.h"

struct Script;
extern int Script_IsOpen(struct Script *script);

void Ov002_UpdateSpriteEffects(Ov002SpriteEffect *slot) {
    int i;
    for (i = 0; i < SPRITE_EFFECT_SLOTS; i++, slot++) {
        if (slot->script != 0) {
            if (Script_IsOpen(slot->script) == 0) {
                slot->script = 0;
                slot->effectId = 0;
            }
        }
    }
}

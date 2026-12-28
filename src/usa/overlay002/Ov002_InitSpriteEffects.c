#include "../game/ov002_board.h"

void Ov002_InitSpriteEffects(Ov002SpriteEffects *effects) {
    int i;
    Ov002SpriteEffect *slot = effects->slots;
    for (i = 0; i < SPRITE_EFFECT_SLOTS; i++) {
        slot->script = 0;
        slot->effectId = 0;
        slot++;
    }
    effects->unk80 = 0;
}

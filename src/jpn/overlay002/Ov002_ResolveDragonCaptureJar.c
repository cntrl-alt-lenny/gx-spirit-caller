#include "../game/ov002_effects.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

/* Try to move face-up Dragons in Attack Position to Defence Position. */
int Ov002_ResolveDragonCaptureJar(Ov002Effect *effect) {
    int player, i;
    char *cursor;
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != COPY(SLOT(effect->player, effect->slot).card)) {
        return 0;
    }
    for (player = 0; player < 2; player++) {
        cursor = ROW_BYTES(player);
        card = &CURSOR_SLOT(cursor).card;
        for (i = 0; i < MONSTER_SLOTS; i++, cursor += sizeof(Ov002Slot),
                card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot))) {
            if (CURSOR_SLOT(cursor).faceUp != 0 && CURSOR_SLOT(cursor).battlePosition == 0 &&
                    card->id != 0 && Ov002_GetSlotType(player, i) == 1) {
                Ov002_TryChangePosition(effect, player, i, 0, 0);
            }
        }
    }
    return 0;
}

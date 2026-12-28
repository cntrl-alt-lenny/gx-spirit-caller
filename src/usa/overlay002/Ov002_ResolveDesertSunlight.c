#include "../game/ov002_effects.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern void Ov002_FlipCardByEffect(const Ov002Effect *effect, int player, int slot, int checkFlip);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

/* Turns the player's monsters to face-up Defence Position. */
int Ov002_ResolveDesertSunlight(Ov002Effect *effect) {
    int i;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            if (Ov002_EffectStillFitsSlot(effect, effect->player, i)) {
                char *cursor = ROW_BYTES(effect->player) + SLOT_OFFSET(i);
                if (CURSOR_SLOT(cursor).faceUp == 0) {
                    if (CURSOR_SLOT(cursor).battlePosition == 0) {
                        Ov002_TryChangePosition(effect, effect->player, i, 1, 1);
                    } else {
                        Ov002_FlipCardByEffect(effect, effect->player, i, 1);
                    }
                } else if (CURSOR_SLOT(cursor).battlePosition == 0) {
                    Ov002_TryChangePosition(effect, effect->player, i, 0, 1);
                }
            }
        }
        return 0x7e;
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}

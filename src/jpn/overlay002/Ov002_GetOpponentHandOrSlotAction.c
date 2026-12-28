#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);

/* Selection filter: any opposing hand card, or an opposing field card the current effect fits. */
int Ov002_GetOpponentHandOrSlotAction(int player, int area, int index) {
    Ov002Effect *effect = EFFECTS.effect;

    if (player != effect->player) {
        if (area == HAND) {
            return PICK_TARGET_MASK;
        }
        if (area <= FIELD_SLOT) {
            if (Ov002_EffectStillFitsSlot(effect, player, area + index) != 0) {
                return PICK_TARGET_MASK;
            }
        }
    }
    return 0;
}

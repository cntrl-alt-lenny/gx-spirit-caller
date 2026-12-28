#include "../game/ov002_effect_steps.h"

extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsUnchosenSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);

/* The first monster that fits becomes a target without asking; the player picks the second one. */
int Ov002_ChooseDDTrapHole(Ov002Effect *effect) {
    int player, slot;

    switch (EFFECTS.choiceState) {
    case 0:
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                if (Ov002_EffectFitsSlot(effect, player, slot)) {
                    Ov002_AddTarget(effect, player, slot);
                    EFFECTS.choiceState++;
                    return 0;
                }
            }
        }
        return 1;
    case 1:
        Ov002_ShowPrompt(effect->player, 0x7b);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsUnchosenSlot);
        EFFECTS.choiceState++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            return 1;
        }
        EFFECTS.choiceState -= 2;
        return 0;
    default:
        return 1;
    }
}

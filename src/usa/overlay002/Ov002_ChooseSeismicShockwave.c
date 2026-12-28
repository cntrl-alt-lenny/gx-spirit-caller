#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsUnusedOpponentSpellZone(Ov002Effect *effect, int player, int slot);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, Ov002SlotTest filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowTargetZone(int player, int area);

/* Choose three different free Spell and Trap zones of the opponent, one after the other. States 0,
 * 2 and 4 start a selection. States 1, 3 and 5 store the picked zone, or go back one state if none
 * was picked. */
int Ov002_ChooseSeismicShockwave(Ov002Effect *effect) {
    switch (EFFECTS.choiceState) {
    case 0:
        Ov002_ShowPrompt(effect->player, 0x144);
        /* fall through */
    case 2:
    case 4:
        Ov002_StartKind10SlotSelection(effect->player, effect->id,
                Ov002_FitsUnusedOpponentSpellZone);
        EFFECTS.choiceState++;
        return 0;

    case 1:
    case 3:
    case 5:
        if (Ov002_IsTargetPicked()) {
            int player = DUEL.selectedPlayer;
            int slot = DUEL.selectedArea + DUEL.selectedIndex;

            Ov002_QueueShowTargetZone(player, slot);
            Ov002_AppendEffectChoice(effect, (u16)((u8)player | ((u8)slot << 8)));
            EFFECTS.choiceState++;
            return 0;
        } else {
            EFFECTS.choiceState--;
            return 0;
        }

    default:
        return 1;
    }
}

#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsUnusedOpponentMonsterZone(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, Ov002SlotTest filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowTargetZone(int player, int area);
extern void Ov002_AppendEffectChoice(Ov002Effect *effect, u16 value);

/* Picks up to three free monster zones of the opponent. choiceCount counts the zones picked so far: with
 * at least one, declining ends the choice. */
int Ov002_ChooseOjamaKing(Ov002Effect *effect) {
    int player, slot;

    switch (EFFECTS.choiceState) {
    case 0:
        if (Ov002_CountSlotsWhere(effect,
                    (Ov002SlotTest)Ov002_FitsUnusedOpponentMonsterZone) == 0) {
            return -1;
        }
        Ov002_ShowPrompt(effect->player, 0x9b);
        Ov002_StartKind10SlotSelection(effect->player, effect->id,
                Ov002_FitsUnusedOpponentMonsterZone);
        EFFECTS.choiceState++;
        return 0;
    case 2:
    case 4:
        Ov002_StartSlotSelection(effect->player, effect->id,
                (int)Ov002_FitsUnusedOpponentMonsterZone);
        EFFECTS.choiceState++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            player = DUEL.selectedPlayer;
            slot = DUEL.selectedArea + DUEL.selectedIndex;
            Ov002_QueueShowTargetZone(player, slot);
            Ov002_AppendEffectChoice(effect, (u16)((u8)player | ((u8)slot << 8)));
            if (Ov002_CountSlotsWhere(effect, Ov002_FitsUnusedOpponentMonsterZone) == 0) {
                return 1;
            }
            EFFECTS.choiceState++;
            return 0;
        }
        if (effect->choiceCount != 0) {
            return 1;
        }
        EFFECTS.choiceState--;
        return 0;
    }
    return 1;
}

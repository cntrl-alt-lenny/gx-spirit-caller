#include "../game/ov002_effect_steps.h"

extern char *Card_GetName(int id);
extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsNewEquipTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_FormatText(char *destination, int format, const char *replacement);

/* The first target is the equip card, the second its new monster. For the second, the computer takes
 * the first slot that fits, starting on the side opposite to the equip card. */
int Ov002_ChooseTailorOfTheFickle(Ov002Effect *effect) {
    char text[256];
    int player, slot, i;
    int equip;

    switch (EFFECTS.choiceState) {
    case 0:
        if (!Ov002_CountFittingSlots(effect)) {
            return 1;
        }
        Ov002_ShowPrompt(effect->player, 0x8b);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsSlot);
        EFFECTS.choiceState++;
        return 0;
    case 2:
        if (!Ov002_CountSlotsWhere(effect, Ov002_FitsNewEquipTarget)) {
            return 1;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            player = (u8)Ov002_GetTargetSlot(effect, 0) ^ 1;
            for (i = 0; i < 2; i++, player ^= 1) {
                for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                    if (Ov002_FitsNewEquipTarget(effect, player, slot)) {
                        Ov002_AddTarget(effect, player, slot);
                        return 1;
                    }
                }
            }
            return 1;
        }
        equip = Ov002_GetTargetSlot(effect, 0);
        Ov002_FormatText(text, 0x8c,
                Card_GetName(SLOT((u8)equip, (u8)((u16)equip >> 8)).card.id));
        Ov002_ShowPrompt(effect->player, (int)text);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsNewEquipTarget);
        EFFECTS.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
            EFFECTS.choiceState++;
            return 0;
        }
        EFFECTS.choiceState--;
        return 0;
    default:
        return 1;
    }
}

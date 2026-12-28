#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

extern int gOv002_PlayerTypes[];
extern int Ov002_FitsSlotFaceUpGroupEffect(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestMultipleDiceRolls(int player, int slot, int count);
extern int Ov002_CountPlayerSlotsWhere(void *effect, int player, Ov002SlotTest test);
extern void Ov002_AskBetweenDieRolls(int text, unsigned int count, unsigned int rollMask);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);

/* targets[2] holds the die value the slot test compares with. */
int Ov002_ResolveRouletteBarrel(Ov002Effect *effect) {
    unsigned a, b;
    int i;
    switch (EFFECTS.resolveResult) {
    case 128:
        Ov002_RequestMultipleDiceRolls(effect->player, effect->slot, 2);
        return 127;
    case 127:
        b = DUEL.replyValues[1];
        a = DUEL.replyValues[0];
        if (a != b) {
            if (gOv002_PlayerTypes[effect->player] == 1) {
                if (a <= b) a = b;
                effect->targets[2] = a;
                if (Ov002_CountPlayerSlotsWhere(effect, 1 - effect->player,
                            (Ov002SlotTest)Ov002_FitsSlotFaceUpGroupEffect)) {
                    DUEL.dialogResult = 1 << a;
                } else {
                    b = DUEL.replyValues[1];
                    a = DUEL.replyValues[0];
                    if (a >= b) a = b;
                    DUEL.dialogResult = 1 << a;
                }
            } else {
                Ov002_AskBetweenDieRolls(0x140, 1, (1 << a) + (1 << b));
            }
        } else {
            DUEL.dialogResult = 1 << a;
        }
        return 126;
    case 126:
        for (i = 1; i <= 6; i++) {
            if (DUEL.dialogResult & (1 << i)) effect->targets[2] = i;
        }
        if (Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotFaceUpGroupEffect) == 0)
            return 0;
        Ov002_ShowPrompt(effect->player, MSG_DESTROY_MONSTER);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_FitsSlotFaceUpGroupEffect);
        return 125;
    case 125:
        if (Ov002_IsTargetPicked() == 0) return 126;
        Ov002_DestroySlot(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
        return 0;
    default:
        return 0;
    }
}

#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_EffectFitsUnmarkedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_AskYesNo(int text);
extern int Ov002_IsTargetPicked(void);
/* Shows the slot as a target. */
extern void Ov002_QueueShowTargetSlot(int player, int area);
extern int Ov002_ReturnSlotsToHand(Ov002Effect *effect, int mask);

/* Requests the return to hand of up to two picked opposing monsters. They are face down or below
 * the first target's Level. A Fusion Monster goes to the Fusion Deck instead.
 * targets[0] and targets[1] mark each player's picked slots, targets[2] keeps that Level. */
int Ov002_ResolveTailSwipe(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
            int target = Ov002_GetTargetSlot(effect, 0);
            int player = target & 0xff;
            int slot = ((u16)target >> 8) & 0xff;

            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                effect->targets[1] = 0;
                effect->targets[0] = 0;
                effect->targets[2] = Ov002_GetSlotLevel(player, slot);
                EFFECTS.targetIndex = 0;        /* counts the monsters picked */
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        if (Ov002_CountSlotsWhere(effect, Ov002_EffectFitsUnmarkedSlot) == 0) return 0x7c;
        if (EFFECTS.targetIndex == 0) {
            Ov002_ShowPrompt(effect->player, 0x61);
            DUEL.dialogResult = 1;
        } else {
            if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) DUEL.dialogResult = 1;
            else Ov002_AskYesNo(0x75);
        }
        return 0x7e;
    case 0x7e:
        if (DUEL.dialogResult == 0) return 0x7c;
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsUnmarkedSlot);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            int player = DUEL.selectedPlayer;
            int slot = DUEL.selectedArea + DUEL.selectedIndex;

            effect->targets[player] |= 1 << slot;
            Ov002_QueueShowTargetSlot(player, slot);
            EFFECTS.targetIndex++;
            return EFFECTS.targetIndex < 2 ? 0x7f : 0x7c;
        }
        return 0x7f;
    case 0x7c:
        Ov002_ReturnSlotsToHand(effect, effect->targets[0] | (effect->targets[1] << 16));
        return 0;
    }
    return 0;
}

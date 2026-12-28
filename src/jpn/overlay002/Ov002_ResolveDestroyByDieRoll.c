#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

/* DUEL.replyValues[0] lies 0xb0 bytes past this label. */
extern char gOv002_DuelRequestAndReply[];

extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyOpposingMonsters(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotOwnAffectedMonster(Ov002Effect *effect, int player, int slot);
extern unsigned int Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern void Ov002_RequestDieRoll(int player, int slot);

/* By the die: 1 or 2 destroys all fitting opposing monsters, 3 to 5 a chosen one, 6 all fitting
 * monsters of the player's own. */
int Ov002_ResolveDestroyByDieRoll(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        switch (*(u16 *)(gOv002_DuelRequestAndReply + 0xb0)) {
        case 1:
        case 2:
            Ov002_DestroySlots(effect, Ov002_GetSlotMaskWhere(effect,
                    (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingMonsters));
            break;
        case 3:
        case 4:
        case 5:
            if (Ov002_CountSlotsWhere(effect,
                        (Ov002SlotTest)Ov002_FitsSlotDestroyOpposingMonsters)) {
                return 0x7e;
            }
            break;
        case 6:
            Ov002_DestroySlots(effect, Ov002_GetSlotMaskWhere(effect,
                    (Ov002SlotTest)Ov002_FitsSlotOwnAffectedMonster));
            break;
        }
        return 0;
    case 0x7e:
        Ov002_ShowPrompt(effect->player, MSG_DESTROY_OPPOSING_MONSTER);
        Ov002_StartSlotSelection(effect->player, effect->id,
                (int)Ov002_FitsSlotDestroyOpposingMonsters);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() == 0) {
            return 0x7e;
        }
        Ov002_DestroySlot(effect, TURN.selectedPlayer,
                TURN.selectedArea + TURN.selectedIndex);
        return 0;
    }
    return 0;
}

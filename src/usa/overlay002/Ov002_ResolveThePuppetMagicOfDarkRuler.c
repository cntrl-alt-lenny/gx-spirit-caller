#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetLevel(int id);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_QueueShowTargetSlot(int player, int area);
extern int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags);
extern int Ov002_EffectFitsUnmarkedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_TrySummonSingleGraveTarget(Ov002Effect *effect);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_IsTargetPicked(void);

/* While slots are chosen, targets[0] and targets[1] are the slot masks of the two players,
 * targets[2] the levels still to pay and targets[3] the first target. */
int Ov002_ResolveThePuppetMagicOfDarkRuler(Ov002Effect *effect, Ov002Effect *previous) {
    int copy;
    int side;
    int slot;
    int packed;
    unsigned int kind;
    unsigned int index;

    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (effect->choiceCount == 1) {
            copy = Ov002_GetTargetCopy(effect, 0);
            packed = Ov002_FindCard(copy);
            kind = ((u16)packed >> 8) & 0xff;
            index = (u16)((u32)packed >> 16);
            if (kind == GRAVE && Ov002_CanSpecialSummonFromGrave(effect->player, effect->player,
                    index) != 0) {
                effect->targets[2] = Card_GetLevel(DUEL.records[copy].id);
                effect->targets[3] = effect->targets[0];
                if (Ov002_CountFittingSlots(effect) != 0) {
                    return 0x7f;
                }
            }
        }
        return 0;
    case 0x7f:
        effect->targets[1] = 0;
        effect->targets[0] = 0;
        Ov002_ShowPrompt(effect->player, 0x46);
        return 0x7e;
    case 0x7e:
        if (Ov002_CountSlotsWhere(effect, Ov002_EffectFitsUnmarkedSlot) == 0) {
            return 0x7c;
        }
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectFitsUnmarkedSlot);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            side = DUEL.selectedPlayer;
            slot = DUEL.selectedArea + DUEL.selectedIndex;
            effect->targets[side] |= 1 << slot;
            effect->targets[2] -= Ov002_GetSlotLevel(side, slot);
            Ov002_QueueShowTargetSlot(side, slot);
            if (--EFFECTS.targetIndex != 0) {
                return 0x7e;
            }
            return 0x7c;
        }
        return 0x7e;
    case 0x7c:
        Ov002_RemoveSlotsFromPlay(effect, effect->targets[0] | (effect->targets[1] << 16), 0);
        return 0x7b;
    case 0x7b:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) != 0) {
            effect->targets[0] = effect->targets[3];
            Ov002_TrySummonSingleGraveTarget(effect);
        }
        break;
    }
    return 0;
}

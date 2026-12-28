#include "../game/ov002_effect.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_effect_steps.h"

/* The next free place in EFFECTS.extraTargets is in the low bits of this word. */
#define EXTRA_CURSOR (*(u32 *)EFFECTS.pad494)


extern int Card_IsAmazoness(int id);
extern int Ov002_ReturnSlotsToHand(Ov002Effect *effect, int mask);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);

/* Returns the Amazoness monsters among the targets of the previous effect to the hand and stores
 * their copies in the extra targets. Then a monster is summoned from the hand, if one may be. */
int Ov002_ResolveDramaticRescue(Ov002Effect *effect, Ov002Effect *previous) {
    int i, mask, side, slot, target;

    switch (EFFECTS.resolveResult) {
    case 0x80:
        mask = 0;
        for (i = 0; i < previous->targetCount; i++) {
            target = Ov002_GetTargetSlot(previous, i);
            slot = (u8)((u16)target >> 8);
            if ((u32)slot <= LAST_MONSTER_SLOT) {
                side = (u8)target;
                if (DUEL.players[side & 1].slots[slot].active != 0) {
                    if (Card_IsAmazoness(Ov002_GetSlotCardId(side, slot)) != 0) {
                        mask |= 1 << (slot + (side << 4));
                    }
                }
            }
        }
        mask = Ov002_ReturnSlotsToHand(effect, mask);
        if (mask == 0) {
            return 0;
        }
        gOv002_ExtraTargets.raw[EXTRA_CURSOR & 127] = 0;
        for (side = 0; side < 2; side++) {
            int slot;

            for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                if (mask & (1 << (slot + (side << 4)))) {
                    Ov002CardWord *card = &DUEL.players[side & 1].slots[slot].card;

                    EFFECTS.extraTargets[EXTRA_CURSOR & 127]++;
                    EFFECTS.extraTargets[(EXTRA_CURSOR + EFFECTS.extraTargets[EXTRA_CURSOR & 127]) &
                                         127] = card->player + (card->index << 1);
                }
            }
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
            return 0;
        }
        side = effect->player;
        i = 0;
        if ((u32)i < DUEL.players[side & 1].handCount) {
            do {
                if (Ov002_CountListableCards(side, effect->id, i) != 0) {
                    Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_HAND);
                    return 0x7e;
                }
                side = effect->player;
                i++;
            } while ((u32)i < DUEL.players[side & 1].handCount);
        }
        Ov002_ShowPrompt(side, MSG_NO_SUMMON);
        return 0x78;
    case 0x7e:
        side = effect->player;
        if (PLAYER_TYPE[side] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(side, effect->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() == 0) {
            return 0x7f;
        }
        side = effect->player;
        Ov002_StartSpecialSummonAskPosition(side, &DUEL.players[side & 1].hand[DUEL.selectedIndex], 1,
                effect->id << 16);
        return 0;
    case 0x78:
        Ov002_QueueSetHandOpen(effect->player, 1);
        Ov002_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x77;
    case 0x77:
        Ov002_QueueSetHandOpen(effect->player, 0);
        return 0;
    default:
        return 0;
    }
}

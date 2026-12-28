#include "../game/ov002_effect_steps.h"

extern int Card_GetAttack(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_DestroyHandCard(int player, int index, const Ov002CardWord *card, int opposing);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueWait(int threshold);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_FitsSlotRevealOpposingMonster(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsVirusDestructionCandidate(Ov002Effect *effect, int player, int slot);
extern int Ov002_RejectRevealSelection(int player, int area, int index);
extern u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);

int Ov002_ResolveVirusDestruction(Ov002Effect *effect) {
    int other = 1 - effect->player;
    int i;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_QueueSetHandOpen(other, 1);
        for (i = 0; i <= 10; i++) {
            if (Ov002_FitsSlotRevealOpposingMonster(effect, other, i)) {
                Ov002_QueueFlipCardDisplay(other, i, 1);
            }
        }
        return 0x7f;
    case 0x7f:
        Ov002_BeginEventGroup();
        Ov002_DestroySlots(effect,
                Ov002_GetSlotMaskWhere(effect, Ov002_IsVirusDestructionCandidate));
        EFFECTS.targetIndex = 0;
        return 0x7e;
    case 0x7e: {
        if (EFFECTS.targetIndex < DUEL.players[other & 1].handCount) {
            int id;
            do {
                id = DUEL.players[other & 1].hand[EFFECTS.targetIndex].id;
                if (Card_IsMonster(id)) {
                    int yes = 0;
                    switch (effect->id) {
                    case CRUSH_CARD_VIRUS:
                        yes = Card_GetAttack(id) >= 1500;
                        break;
                    case DECK_DEVASTATION_VIRUS:
                        yes = Card_GetAttackOrUnknown(id) <= 1500;
                        break;
                    }
                    if (yes) {
                        Ov002_DestroyHandCard(other, EFFECTS.targetIndex,
                                &DUEL.players[other & 1].hand[EFFECTS.targetIndex], 1);
                        return 0x7e;
                    }
                }
                EFFECTS.targetIndex++;
            } while (EFFECTS.targetIndex < DUEL.players[other & 1].handCount);
        }
        return 0x7d;
    }
    case 0x7d: {
        int player;
        Ov002_EndEventGroup();
        player = effect->player;
        Ov002_AddPlayerEffect(1 - player, effect->id, (u16)(((u8)((DUEL.turnPlayer == player) +
                4) << 4) | 1), 0);
        return 0x7c;
    }
    case 0x7c:
        if (DUEL.players[other & 1].handCount == 0) {
            if (!Ov002_CountSlotsWhere(effect,
                    (Ov002SlotTest)Ov002_FitsSlotRevealOpposingMonster)) {
                return 0;
            }
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_QueueWait(30);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_RejectRevealSelection);
        }
        return 0x7b;
    case 0x7b:
        for (i = 0; i <= 10; i++) {
            if (Ov002_FitsSlotRevealOpposingMonster(effect, other, i)) {
                Ov002_QueueFlipCardDisplay(other, i, 0);
            }
        }
        Ov002_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}

#include "../game/ov002_effect_steps.h"

extern int Card_GetAttack(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern int Ov002_DestroySlots(int, int);
extern void Ov002_DestroyHandCard(void *self, int, int, int);
extern void Ov002_AddPlayerEffect(int player, int, int, int);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueWait(int threshold);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_FitsSlotRevealOpposingMonster(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsVirusDestructionCandidate(Ov002Effect *self, int player, int idx);
extern int Ov002_RejectRevealSelection(void);
extern unsigned Ov002_GetSlotMaskWhere(void *effect, int (*test)(void *, int, int));
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void func_ov002_02259204(int filter);

int func_ov002_0221356c(Ov002Effect *effect) {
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
        func_ov002_021e2a4c();
        Ov002_DestroySlots((int)effect, Ov002_GetSlotMaskWhere(effect, (int (*)(void *, int,
                int))Ov002_IsVirusDestructionCandidate));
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
                        Ov002_DestroyHandCard(other, EFFECTS.targetIndex, (int)&DUEL.players[other &
                                1].hand[EFFECTS.targetIndex], 1);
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
        func_ov002_021e2b6c();
        player = effect->player;
        Ov002_AddPlayerEffect(1 - player, effect->id, (u16)(((u8)((DUEL.turnPlayer == player) +
                4) << 4) | 1), 0);
        return 0x7c;
    }
    case 0x7c:
        if (DUEL.players[other & 1].handCount == 0) {
            if (!Ov002_CountSlotsWhere(effect, Ov002_FitsSlotRevealOpposingMonster)) {
                return 0;
            }
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_QueueWait(30);
        } else {
            func_ov002_02259204((int)Ov002_RejectRevealSelection);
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

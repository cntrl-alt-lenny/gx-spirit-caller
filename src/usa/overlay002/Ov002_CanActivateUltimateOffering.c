#include "../game/ov002_chain.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_summon_rules.h"

/* This label starts at the copy flags of the first link. */
extern struct {
    u16 : 6, copy : 9, : 1;
    char rest[sizeof(Ov002Effect) - sizeof(u16)];
} gOv002_ChainLinks_CopyFlags[];

/* Subtract consecutive uses of this copy from the number of playable monsters in hand. */
int Ov002_CanActivateUltimateOffering(Ov002Effect *effect) {
    int allowedPhase;
    int i, count;

    if (DUEL.turnPlayer == effect->player) {
        allowedPhase = DUEL.phase == MAIN_PHASE_1 || DUEL.phase == MAIN_PHASE_2;
    } else {
        allowedPhase = DUEL.phase == BATTLE_PHASE;
    }
    if (allowedPhase && DUEL.players[effect->player & 1].lifePoints > 500) {
        count = 0;
        i = 0;
        if (i < DUEL.players[effect->player & 1].handCount) {
            do {
                if (Ov002_GetNormalSummonOrSetMask(effect->player,
                        COPY(DUEL.players[effect->player & 1].hand[i]))) {
                    count++;
                }
                i++;
            } while (i < DUEL.players[effect->player & 1].handCount);
        }
        if (count != 0) {
            for (i = EFFECTS.current - 1; i >= 0; i--) {
                if (gOv002_ChainLinks_CopyFlags[i].copy != effect->copy) {
                    break;
                }
                count--;
            }
            if (count != 0) {
                return 2;
            }
        }
    }
    return effect->category != 3;
}

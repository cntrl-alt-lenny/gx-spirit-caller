#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_battle.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_AiHasDiscardCandidate(int player);
extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence,
        int faceUpOnly);

int Ov002_AiRepliesWithRopeOfLife(Ov002Effect *effect) {
    int attack, defence;
    u32 i;

    if (DUEL.players[effect->player & 1].handCount > 2) {
        return 0;
    }
    if (Ov002_AiHasDiscardCandidate(effect->player) == 0) {
        return 0;
    }
    Ov002_AiGetHighestAttackAndDefense(1 - effect->player, &attack, &defence, 1);
    for (i = 0; i < EFFECTS.eventCount; i++) {
        if (EFFECTS.events[i] == EVENT_DESTROYED) {
            int id = DUEL.records[gOv002_Chain_EventDetails[i].copy].id;
            if ((int)Card_GetLevel(id) > 4) {
                return 1;
            }
            if (Card_IsSpecialSummonOnly(id) != 0) {
                return 1;
            }
            if (Card_GetAttack(id) > 1400 && Card_GetAttack(id) + 800 >= attack) {
                return 1;
            }
        }
    }
    return 0;
}

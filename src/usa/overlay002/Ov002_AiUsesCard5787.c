#include "../game/ov002_ai.h"
#include "../game/ov002_field.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int));
extern int Card_IsArchfiend(int id);

/* Use it when the opponent has at most 2000 LP, the Battle Phase can still be entered and the
 * player has two or more face-up Archfiends in monster zones. One with slot flag 1 or 2 set does not
 * count. */
int Ov002_AiUsesCard5787(Ov002Effect *effect) {
    if (DUEL.players[(1 - effect->player) & 1].lifePoints > 2000) {
        return 0;
    }
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    return Ov002_CountFaceUpMonstersWhere(effect->player, Card_IsArchfiend) >= 2;
}

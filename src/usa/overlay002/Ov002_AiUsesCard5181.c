#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prediction.h"

extern int Card_GetAttack(int id);

/* With at most 4000 life points left, yes if the listed card and the own monsters together
 * have enough ATK for the opponent's life points. */
int Ov002_AiUsesCard5181(Ov002Effect *effect) {
    int player;
    int attack;

    if (DUEL.players[effect->player & 1].lifePoints > 4000) {
        return 0;
    }
    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        int id = Ov002_GetChosenListCard()->id;

        player = effect->player;
        attack = Card_GetAttack(id);
        attack += Ov002_AiSumMonsterAttack(player, player);
        if (attack >= DUEL.players[(1 - effect->player) & 1].lifePoints) {
            return 1;
        }
    }
    return 0;
}

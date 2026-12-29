#include "../game/ov002_ai.h"
#include "../game/card_data.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prediction.h"

extern int Card_GetAttack(int id);
extern int Card_GetFlipKind(int id);

int Ov002_AiUsesMonsterReborn(Ov002Effect *effect) {
    Ov002CardWord *chosen;
    int id;
    int attack, defence;

    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        chosen = Ov002_GetChosenListCard();
        id = chosen->id;
        Ov002_AiGetHighestAttackAndDefense(1 - effect->player, &attack, &defence, 0);
        if (Card_GetAttack(id) > 1700 && Card_GetAttack(id) > (attack > defence ? attack :
                defence) ||
                Card_GetFrame(id) != 0 && Card_GetFlipKind(id) == 0) {
            if (chosen->player != effect->player) {
                if (Ov002_AiIsGraveBenefitCard(id) != 0) {
                    return 0;
                }
            }
            return 1;
        }
    }
    return 0;
}

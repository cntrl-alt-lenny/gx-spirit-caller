#include "../game/ov002_ai.h"

extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence,
        int faceUpOnly);
extern int Card_GetAttack(int id);
extern int Card_GetFrame(int id);
extern int Card_GetFlipKind(int id);
extern int Ov002_AiIsGraveBenefitCard(int id);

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

#include "../game/ov002_ai.h"

extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_GetFrame(int id);
extern void Ov002_AiGetHighestAttackAndDefense(int player, int *attack, int *defence,
        int faceUpOnly);

int Ov002_AiUsesTheShallowGrave(Ov002Effect *effect) {
    int threshold = 0;
    int id;
    int attack, defence;

    if (Ov002_AiChooseOneListCard(1 - effect->player, effect->id, 0) >= 0) {
        id = Ov002_GetChosenListCard()->id;
        if (Card_GetAttack(id) > Card_GetDefence(id)) {
            threshold = Card_GetAttack(id);
        } else {
            threshold = Card_GetDefence(id);
        }
    }
    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) < 0) {
        goto reject;
    }
    id = Ov002_GetChosenListCard()->id;
    Ov002_AiGetHighestAttackAndDefense(1 - effect->player, &attack, &defence, 0);
    if (threshold <= ((attack > defence) ? attack : defence)) {
        threshold = (attack > defence) ? attack : defence;
    }
    if (Card_GetAttack(id) > 1700) {
        if (Card_GetDefence(id) >= threshold) {
            goto accept;
        }
    }
    if (Card_GetFrame(id) != 1) {
        goto reject;
    }
accept:
    return 1;
reject:
    return 0;
}

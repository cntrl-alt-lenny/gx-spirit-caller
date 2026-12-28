#include "../game/ov002_duel.h"
#include "../game/ov002_effect_steps.h"

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_DiscardHandCardAsCost(int player, int handIndex);
extern Ov002CardWord *Ov002_GetListCard(int index);
extern int Ov002_GetCardListCount(void);

/* Discard the hand one card per step. Automatically record every listed revival target
 * and store the total in choiceCount. */
int Ov002_StartRopeOfLife(Ov002Effect *effect) {
    int i;

    switch (EFFECTS.startState) {
    case 0:
        Ov002_BeginEventGroup();
        EFFECTS.startState++;
        return 0;
    case 1: {
        int player = effect->player;

        if (DUEL.players[player & 1].handCount != 0) {
            Ov002_DiscardHandCardAsCost(player, 0);
            return 0;
        }
        Ov002_EndEventGroup();
        EFFECTS.startState++;
        return 0;
    }
    case 2:
        Ov002_ListCards(effect->player, effect->id, 0);
        for (i = 0; i < Ov002_GetCardListCount(); i++) {
            Ov002CardWord *ownerCard = Ov002_GetListCard(i);
            Ov002CardWord *indexCard = Ov002_GetListCard(i);

            effect->targets[i] = indexCard->index * 2 + ownerCard->player;
        }
        effect->choiceCount = (u16)Ov002_GetCardListCount();
        break;
    }
    return 1;
}

#include "../game/ov002_effect_steps.h"

extern u16 gOv002_ExtraTargets[]; /* EFFECTS.extraTargets */
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* Lists the hand card at handIndex if it is a monster that can be Special Summoned and is not yet
 * picked. The ring holds the number of picked copies, then the copies. */
void Ov002_ListCardsForDramaticRescue(int player, int unusedEffectId, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;
    int i, count, start;
    unsigned int copy;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    start = EFFECTS.nextExtraTarget;
    count = gOv002_ExtraTargets[start & 127];
    i = 0;
    if (count > 0) {
        copy = COPY(DUEL.players[player & 1].hand[handIndex]);
        do {
            i++;
            {
                u16 picked = EFFECTS.extraTargets[(start + i) & 127];

                if (picked == copy) {
                    return;
                }
            }
        } while (i < count);
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}

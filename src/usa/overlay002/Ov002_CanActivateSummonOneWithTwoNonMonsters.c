#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* Besides this card, the hand must hold a monster that can be summoned and two other cards that
 * are no monsters. */
int Ov002_CanActivateSummonOneWithTwoNonMonsters(Ov002Effect *effect, Ov002Effect *context) {
    u32 i;
    int nonMonsters = 0;
    int summonable = 0;
    u32 count;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    count = DUEL.players[effect->player & 1].handCount;
    for (i = 0; i < count; i++) {
        Ov002CardWord *card = &DUEL.players[effect->player & 1].hand[i];

        if (effect->copy != COPY_AT(card)) {
            int id = card->id;

            if (Card_IsMonster(id) != 0) {
                if (Ov002_CanSpecialSummonCard(effect->player, id) != 0) {
                    summonable++;
                }
            } else {
                nonMonsters++;
            }
        }
        count = DUEL.players[effect->player & 1].handCount;
    }
    if (summonable == 0) {
        return 0;
    }
    return nonMonsters >= 2;
}

#include "../game/ov002_effect.h"
#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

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
    count = gOv002_ExtraTargets.raw[start & 127];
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

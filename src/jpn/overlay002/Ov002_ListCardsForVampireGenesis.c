#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);

/* First test a discard against lower-level monsters in the Graveyard.
 * After the discard, targets[2] holds the level limit for the revival list. */
void Ov002_ListCardsForVampireGenesis(int player, int unusedCard, int handIndex) {
    int id;
    int level = EFFECTS.effect->targets[2];
    if (level == 0) {
        unsigned int offset = ((unsigned int)player & 1) * (int)sizeof(Ov002Player);
        unsigned int base = (unsigned int)&DUEL + offset;
        id = ((Ov002Player *)base)->hand[handIndex].id;
        unsigned int i;
        Ov002CardWord *card;
        char *state;
        if (Card_IsMonster(id) == 0) {
            return;
        }
        if (Card_GetType(id) != 2) {
            return;
        }
        if ((int)Card_GetLevel(id) <= 1) {
            return;
        }
        state = (char *)&DUEL + offset;
        if (Ov002_GoesToGrave(COPY(((Ov002Player *)state)->hand[handIndex])) == 0) {
            return;
        }
        int handLevel = Card_GetLevel(id);
        i = 0;
        /* Keep the graveCount base separate from the graveyard cursor. */
        if (*(unsigned int *)((char *)&DUEL.players[0].graveCount + offset) > i) {
            card = ((Ov002Player *)base)->grave;
            do {
                int other = card->id;
                if (Card_GetType(other) == 2 && (int)Card_GetLevel(other) < handLevel &&
                        Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, HAND, handIndex);
                    return;
                }
                i++;
                card++;
            } while (i < ((Ov002Player *)state)->graveCount);
        }
    } else {
        int side = player & 1;
        unsigned int i = 0;
        if (DUEL.players[side].graveCount > i) {
            Ov002CardWord *card;
            Ov002Player *owner = (Ov002Player *)((char *)&DUEL + side * sizeof(Ov002Player));
            card = owner->grave;
            do {
                int id = card->id;
                if (Card_IsMonster(id) != 0 && Card_GetType(id) == 2 &&
                        (int)Card_GetLevel(id) < level &&
                        Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
                i++;
                card++;
            } while (i < owner->graveCount);
        }
    }
}

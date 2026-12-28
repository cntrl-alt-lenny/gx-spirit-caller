#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_GoesToGrave(int arg0);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

/* While targets[2] is 0: the hand card at index filter, if it is a type 2 monster to discard and
 * the Grave has a lower-level type 2 monster that can be Special Summoned from there. Otherwise: all
 * such monsters in the Grave below the level held in targets[2]. */
void Ov002_ListCardsForVampireGenesis(int player, int unusedCard, int filter) {
    int id;
    int level = EFFECTS.effect->targets[2];
    if (level == 0) {
        unsigned int offset = ((unsigned int)player & 1) * (int)sizeof(Ov002Player);
        unsigned int base = (unsigned int)&DUEL + offset;
        id = ((Ov002CardWord *)(base + filter * 4 + 0x120))->id;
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
        if (Ov002_GoesToGrave(COPY(((Ov002Player *)state)->hand[filter])) == 0) {
            return;
        }
        int handLevel = Card_GetLevel(id);
        i = 0;
        if (*(unsigned int *)((char *)&DUEL.players[0].graveCount + offset) > i) {
            card = (Ov002CardWord *)(base + 0x418);
            do {
                int other = card->id;
                if (Card_GetType(other) == 2 && (int)Card_GetLevel(other) < handLevel &&
                        Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, HAND, filter);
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
            char *state = (char *)&DUEL + side * (int)sizeof(Ov002Player);
            card = (Ov002CardWord *)(state + 0x418);
            do {
                int id = card->id;
                if (Card_IsMonster(id) != 0 && Card_GetType(id) == 2 &&
                        (int)Card_GetLevel(id) < level &&
                        Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
                i++;
                card++;
            } while (i < ((Ov002Player *)state)->graveCount);
        }
    }
}

#include "../game/ov002_battle.h"

struct Count { unsigned int count; char pad[0x864]; };
extern struct Count gOv002_Duel_GraveCount[];
extern unsigned int Card_GetIcon(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int copy);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* With bit 28 of the filter: Graveyard monsters with at most the ATK in its low bits. Otherwise
 * the filter is a hand index, listed if it is an Equip card (icon 3) that would go to the
 * Graveyard. */
void Ov002_ListCardsForArmedChanger(int player, int unusedEffectId, int filter) {
    unsigned int value = filter;
    if (value & 0x10000000) {
        int offset;
        unsigned int i = 0;
        offset = player & 1;
        offset *= sizeof(Ov002Player);
        if (*(unsigned int *)(offset + (unsigned int)gOv002_Duel_GraveCount) > i) {
            Ov002CardWord *card;
            unsigned int maxAttack = value & 0x0fffffff;
            Ov002Player *row = (Ov002Player *)((char *)&DUEL + offset);
            card = row->grave;
            do {
                int id = card->id;
                if (Card_IsMonster(id) != 0 &&
                        (unsigned int)Card_GetAttackOrUnknown(id) <= maxAttack)
                    Ov002_AddToCardList(player, GRAVE, i);
                i++;
                card++;
            } while (i < row->graveCount);
        }
    } else {
        int offset;
        Ov002CardWord *hand;
        offset = player & 1;
        offset *= sizeof(Ov002Player);
        hand = (Ov002CardWord *)(offset + (unsigned int)&DUEL + 0x120);
        if (Card_GetIcon(hand[value].id) == 3) {
            if (Ov002_GoesToGrave(COPY(hand[value])) != 0)
                Ov002_AddToCardList(player, HAND, value);
        }
    }
}

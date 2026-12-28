#include "../game/ov002_effect_steps.h"

#define MAX_LEVEL 12

extern int Card_IsMonster(int id);
extern int Card_IsAncientGear(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CanMakeCardListLevelSum(int n, int target);

/* Lists the Ancient Gear monsters in the Graveyard whose Level helps to add up exactly to a total.
 * filter holds that total in its high half. If that is 0, its low half is a hand index: the card there
 * must be an Ancient Gear monster of Level 5 or more, and the total is twice its Level. */
void Ov002_ListCardsForAncientGearFactory(int player, int unusedCard, int filter) {
    unsigned int packed = filter;
    int counts[MAX_LEVEL + 1];
    int target = (u16)(packed >> 16);
    u16 handIndex = packed;
    Ov002CardWord *card;
    Ov002Player *owner;
    u32 i;
    int level, other, n, c;

    if (target == 0) {
        /* The address is built in steps to keep the original's registers. */
        int address = player & 1;
        Ov002CardWord *hand;

        address *= sizeof(Ov002Player);
        address += (u32)&DUEL;
        hand = ((Ov002Player *)address)->hand;
        int id = hand[handIndex].id;

        if (Card_IsMonster(id) == 0) {
            return;
        }
        if (Card_IsAncientGear(id) == 0) {
            return;
        }
        target = Ov002_GetHandCardLevel(player, COPY(hand[handIndex]));
        if (target <= 4) {
            return;
        }
        target *= 2;
    }
    for (level = 1; level <= MAX_LEVEL; level++) {
        counts[level] = 0;
    }
    i = 0;
    if (DUEL.players[player & 1].graveCount > i) {
        owner = &DUEL.players[player & 1];
        card = owner->grave;
        do {
            int id = card->id;

            if (Card_IsMonster(id) != 0 && Card_IsAncientGear(id) != 0) {
                counts[Card_GetLevel(id)]++;
            }
            i++;
            card++;
        } while (i < owner->graveCount);
    }
    for (level = MAX_LEVEL; level >= 1; level--) {
        if (counts[level] != 0) {
            /* The ring is scratch space here: it gets the Levels of all the other cards. */
            n = 0;
            for (other = MAX_LEVEL; other >= 1; other--) {
                for (c = (level == other); c < counts[other]; c++) {
                    EFFECTS.extraTargets[(EFFECTS.nextExtraTarget + n) & 0x7f] = (u16)other;
                    n++;
                }
            }
            if (Ov002_CanMakeCardListLevelSum(n - 1, target - level) == 0) {
                counts[level] = 0;
            }
        }
    }
    i = 0;
    if (DUEL.players[player & 1].graveCount > i) {
        Ov002CardWord *card;
        Ov002Player *owner;

        owner = &DUEL.players[player & 1];
        card = owner->grave;
        do {
            int id = card->id;

            if (Card_IsMonster(id) != 0 && Card_IsAncientGear(id) != 0 &&
                    counts[Card_GetLevel(id)] != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            card++;
        } while (i < owner->graveCount);
    }
}

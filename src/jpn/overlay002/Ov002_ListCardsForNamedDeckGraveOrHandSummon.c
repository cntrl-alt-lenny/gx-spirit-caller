#include "../game/ov002_effect_steps.h"

extern int func_ov002_021ca310(int, int);
extern int Card_HasSameName(int first, int second);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern char data_ov002_022cf098[];
extern char data_ov002_022cf09c[];
extern char data_ov002_022cf0a0[];

void Ov002_ListCardsForNamedDeckGraveOrHandSummon(int player, int effectId, int unusedFilter) {
    u32 i;
    int offset;
    int id;
    Ov002CardWord *p;
    char *row;

    switch (effectId) {
    case 0x1610:
        id = BUSTER_BLADER;
        break;
    case SKILLED_DARK_MAGICIAN:
        id = DARK_MAGICIAN;
        break;
    case 0x167d:
        id = 0x167c;
        break;
    case DEDICATION_THROUGH_LIGHT_AND_DARKNESS:
        id = DARK_MAGICIAN_OF_CHAOS;
        break;
    case BONDING_H2O:
        id = WATER_DRAGON;
        break;
    case PHOTON_GENERATOR_UNIT:
        id = CYBER_LASER_DRAGON;
        break;
    }
    if (!func_ov002_021ca310(player, id)) {
        return;
    }
    offset = (player & 1) * (int)sizeof(Ov002Player);
    i = 0;
    if (i < *(u32 *)(data_ov002_022cf09c + offset)) {
        row = ((char *)&DUEL) + offset;
        p = (Ov002CardWord *)(row + 0x260);
        do {
            if (Card_HasSameName(p->id, id)) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
            p++;
        } while (i < *(u32 *)(row + 0x10));
    }
    if (!Ov002_CountActiveCards(NECROVALLEY) || Ov002_CountActiveCardsOf(player, 0x158b, -1)) {
        Ov002CardWord *q;
        char *row2;
        i = 0;
        if (i < *(u32 *)(data_ov002_022cf0a0 + offset)) {
            row2 = ((char *)&DUEL) + offset;
            q = (Ov002CardWord *)(row2 + 0x418);
            do {
                if (Card_HasSameName(q->id, id)) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
                i++;
                q++;
            } while (i < *(u32 *)(row2 + 0x14));
        }
    }
    {
        Ov002CardWord *p3;
        char *row3;
        i = 0;
        if (i < *(u32 *)(data_ov002_022cf098 + offset)) {
            row3 = ((char *)&DUEL) + offset;
            p3 = (Ov002CardWord *)(row3 + 0x120);
            do {
                if (Card_HasSameName(p3->id, id)) {
                    Ov002_AddToCardList(player, HAND, i);
                }
                i++;
                p3++;
            } while (i < *(u32 *)(row3 + 0xc));
        }
    }
}

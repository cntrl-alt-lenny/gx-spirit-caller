#include "game/ov002_areas.h"

typedef struct {
    unsigned int id : 13;
    unsigned int flag : 1;
    unsigned int pad : 8;
    unsigned int kind : 8;
    unsigned int top : 2;
} Card;
typedef struct { char pad[0x1da2]; unsigned short ids[5]; } Global;
extern Global data_ov002_022cf16c;
typedef struct { unsigned int count; char pad[0x864]; } CountRow;
extern CountRow data_ov002_022cf17c[];
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForPainfulChoice(int player, int unused, int mode) {
    if (mode != 0) {
        int i;
        int other = 1 - player;
        char *base = (char *)&data_ov002_022cf16c + (other & 1) * 0x868;
        for (i = 0; i < 5; i++) {
            unsigned int j;
            for (j = 0; j < *(unsigned int *)(base + 0x10); j++) {
                if (data_ov002_022cf16c.ids[i] == ((Card *)(base + 0x260))[j].id) break;
            }
            Ov002_AddToCardList(other, DECK, j);
        }
        return;
    }
    {
        Card *p;
        char *base;
        unsigned int i = 0;
        if (data_ov002_022cf17c[player & 1].count > i) {
            base = (char *)&data_ov002_022cf16c + 0x868 * (player & 1);
            p = (Card *)(base + 0x260);
            do {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, p->kind * 2 +
                        p->flag) == 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
                i++;
                p++;
            } while (i < *(unsigned int *)(base + 0x10));
        }
    }
}











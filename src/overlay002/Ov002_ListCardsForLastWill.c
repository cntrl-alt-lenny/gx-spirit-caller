#include "game/ov002_areas.h"

typedef struct {
    unsigned int id : 13;
    unsigned int flag : 1;
    unsigned int pad : 8;
    unsigned int kind : 8;
    unsigned int top : 2;
} Card;

extern char data_ov002_022cf16c[];
extern unsigned int data_ov002_022cf17c[];
extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int func_ov002_021ca440(int player, int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForLastWill(int player, int unused1, int unused2) {
    unsigned int i = 0;
    int off = (player & 1) * 0x868;
    int id;
    Card *p;
    char *row;
    if (*(unsigned int *)((char *)data_ov002_022cf17c + off) > i) {
        row = data_ov002_022cf16c + off;
        p = (Card *)(row + 0x260);
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 0x5dc &&
                func_ov002_021ca440(player, id) != 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, p->kind * 2 +
                        p->flag) == 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(row + 0x10));
    }
}

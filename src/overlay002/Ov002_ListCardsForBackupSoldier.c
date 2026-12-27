#include "game/ov002_areas.h"

typedef struct { unsigned int id : 13; unsigned int rest : 19; } Card;
extern char data_ov002_022cf16c[];
extern unsigned int data_ov002_022cf180[];
extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsEffectMonster(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForBackupSoldier(int player, int unused1, int unused2) {
    unsigned int i = 0;
    int off = (player & 1) * 0x868;
    int id;
    Card *p;
    char *row;
    if (*(unsigned int *)((char *)data_ov002_022cf180 + off) > i) {
        row = data_ov002_022cf16c + off;
        p = (Card *)(row + 0x418);
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 0x5dc && Card_IsEffectMonster(id) == 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(row + 0x14));
    }
}

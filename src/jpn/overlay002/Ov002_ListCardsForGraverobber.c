#include "game/ov002_areas.h"

typedef struct {
    unsigned int id : 13;
    unsigned int rest : 19;
} Card;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];
extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForGraverobber(int arg0, int unused1, int unused2) {
    unsigned int i;
    Card *p;
    char *base;
    int player = 1 - arg0;
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf0a0 + (player & 1) * 0x868) > i) {
        base = data_ov002_022cf08c + (player & 1) * 0x868;
        p = (Card *)(base + 0x418);
        do {
            if (Card_GetType(p->id) == 0x16) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            p++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}

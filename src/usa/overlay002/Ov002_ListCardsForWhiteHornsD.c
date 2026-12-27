#include "game/ov002_areas.h"
#include "ov002_core.h"
extern int data_ov002_022cf0a0[];
extern unsigned int Card_GetType(int id);

struct Ov002Ent {
    unsigned int id : 13;
    unsigned int rest : 19;
};

void Ov002_ListCardsForWhiteHornsD(int player, int unused1, int unused2) {
    unsigned int i = 0;
    struct Ov002Ent *e;
    char *base;
    int p = 1 - player;
    int off = (p & 1) * 0x868;
    if (*(unsigned int *)((char *)data_ov002_022cf0a0 + off) > i) {
        base = (char *)data_ov002_022cf08c + off;
        e = (struct Ov002Ent *)(base + 0x418);
        do {
            if (Card_GetType(e->id) == 0x16) {
                Ov002_AddToCardList(p, GRAVE, i);
            }
            i++;
            e++;
        } while (i < *(unsigned int *)(base + 0x14));
    }
}

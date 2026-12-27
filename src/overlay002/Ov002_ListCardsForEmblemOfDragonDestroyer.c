#include "game/ov002_areas.h"

typedef unsigned int u32;
struct Card { u32 id:13; u32 rest:19; };
extern int Card_HasSameName(int first, int second);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf17c[];
extern char data_ov002_022cf180[];
void Ov002_ListCardsForEmblemOfDragonDestroyer(int player, int id, int unused2) {
    u32 i;
    int off;
    int match;
    if (id == 0x1629) match = 0x1377;
    off = (player & 1) * 0x868;
    i = 0;
    if (*(u32 *)(data_ov002_022cf17c + off) > i) {
        struct Card *p;
        char *base = data_ov002_022cf16c + off;
        p = (struct Card *)(base + 0x260);
        do {
            if (Card_HasSameName(p->id, match))
                Ov002_AddToCardList(player, DECK, i);
            i++;
            p++;
        } while (i < *(u32 *)(base + 0x10));
    }
    if (Ov002_CountActiveCards(0x159d)) {
        if (!Ov002_CountActiveCardsOf(player, 0x158b, -1)) return;
    }
    i = 0;
    if (*(u32 *)(data_ov002_022cf180 + off) > i) {
        struct Card *p;
        char *base = data_ov002_022cf16c + off;
        p = (struct Card *)(base + 0x418);
        do {
            if (Card_HasSameName(p->id, match))
                Ov002_AddToCardList(player, GRAVE, i);
            i++;
            p++;
        } while (i < *(u32 *)(base + 0x14));
    }
}


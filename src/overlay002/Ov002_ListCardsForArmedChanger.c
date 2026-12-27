#include "game/ov002_areas.h"

struct Card { unsigned id:13; unsigned side:1; unsigned pad:8; unsigned index:8; unsigned rest:2; };
struct Player { char pad[0x120]; struct Card cards[190]; char tail[0x450]; };
extern char data_ov002_022cf16c[];
struct Count { unsigned int count; char pad[0x864]; };
extern struct Count data_ov002_022cf180[];
extern unsigned int Card_GetIcon(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForArmedChanger(int player, int unused, int argArg) {
    unsigned int arg = argArg;
    if (arg & 0x10000000) {
        int off;
        unsigned int i = 0;
        off = player & 1;
        off *= 0x868;
        if (*(unsigned int *)(off + (unsigned int)data_ov002_022cf180) > i) {
            struct Card *e;
            unsigned int limit = arg & 0x0fffffff;
            char *base = data_ov002_022cf16c + off;
            e = (struct Card *)(base + 0x418);
            do {
                int id = e->id;
                if (Card_IsMonster(id) != 0 && (unsigned int)Card_GetAttackOrUnknown(id) <= limit)
                    Ov002_AddToCardList(player, GRAVE, i);
                i++;
                e++;
            } while (i < *(unsigned int *)(base + 0x14));
        }
    } else {
        int off;
        struct Card *cards;
        off = player & 1;
        off *= 0x868;
        cards = (struct Card *)(off + (unsigned int)data_ov002_022cf16c + 0x120);
        if (Card_GetIcon(cards[arg].id) == 3) {
            if (Ov002_GoesToGrave(cards[arg].index * 2 + cards[arg].side) != 0)
                Ov002_AddToCardList(player, HAND, arg);
        }
    }
}







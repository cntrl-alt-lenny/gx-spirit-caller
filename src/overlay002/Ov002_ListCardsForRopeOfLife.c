#include "game/ov002_areas.h"

struct Event { unsigned id:9; unsigned pad:7; unsigned flag16:1; unsigned pad17:2; unsigned kind:4; unsigned rest:9; };
struct Card { unsigned id:13; unsigned rest:19; };
extern char data_ov002_022ce288[];
extern struct Event data_ov002_022ce884[];
extern char data_ov002_022cf16c[];
extern int Card_IsMonster(int id);
extern int Ov002_FindInGrave(int player, int copy);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForRopeOfLife(int player, int unused1, int unused2) {
    unsigned i = 0;
    char *types;
    struct Event *event;
    char *base;
    int idx;
    if (*(unsigned *)(data_ov002_022ce288 + 0x5d4) <= i) return;
    base = data_ov002_022cf16c + (player & 1) * 0x868;
    types = data_ov002_022ce288;
    event = data_ov002_022ce884;
    do {
        if ((unsigned char)types[0x5dc] == 0x16 && event->flag16 != 0 && ((*(unsigned *)event << 16) >> 31) != 0 && event->kind == 14) {
            idx = Ov002_FindInGrave(player, event->id);
            if (idx >= 0 && Card_IsMonster(((struct Card *)(base + 0x418))[idx].id) != 0 && func_ov002_021c33e4(player, player, idx) != 0) {
                Ov002_AddToCardList(player, GRAVE, idx);
            }
        }
        i++;
        types++;
        event++;
    } while (i < *(unsigned *)(data_ov002_022ce288 + 0x5d4));
}


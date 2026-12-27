#include "game/ov002_areas.h"

struct Slot { unsigned int id : 13; };
extern char data_ov002_022cf08c[];
struct CountRow { unsigned int count; char padding[0x864]; };
extern struct CountRow data_ov002_022cf09c[];
extern struct CountRow data_ov002_022cf0a4[];
extern int func_ov002_021ca310(int arg0, int arg1);
extern int Ov002_CanFuseFromDeck(int player, int key);
extern int Ov002_GetDeckFusionMaterialAction(int player, int area, int index);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForFutureFusion(int playerArg, int unused, int modeArg) {
    unsigned int player = playerArg;
    unsigned int mode = modeArg;
    unsigned int side;
    unsigned int offset;
    unsigned int i;
    if (mode == 0) {
        unsigned int count;
        side = player & 1;
        offset = side * 0x868;
        count = data_ov002_022cf0a4[side].count;
        i = 0;
        if (count > i) {
            struct Slot *slot;
            char *base = offset + data_ov002_022cf08c;
            slot = (struct Slot *)(base + 0x3a0);
            do {
                int id = slot->id;
                if (func_ov002_021ca310(player, id) != 0) {
                    if (Ov002_CanFuseFromDeck(player, id) != 0)
                        Ov002_AddToCardList(player, EXTRA_DECK, i);
                }
                i++;
                slot++;
            } while (i < *(unsigned int *)(base + 0x18));
        }
    } else {
        unsigned int count;
        side = player & 1;
        offset = side * 0x868;
        count = data_ov002_022cf09c[side].count;
        i = 0;
        if (count > i) {
            char *base = offset + data_ov002_022cf08c;
            do {
                if (Ov002_GetDeckFusionMaterialAction(player, DECK, i) != 0)
                    Ov002_AddToCardList(player, DECK, i);
                i++;
            } while (i < *(unsigned int *)(base + 0x10));
        }
    }
}

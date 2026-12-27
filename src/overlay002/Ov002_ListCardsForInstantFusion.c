#include "game/ov002_areas.h"
#include "game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int func_02031684(int x);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_02030b84(int a0);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForInstantFusion(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf16c.players[b0].extraCount;
    if (cnt > idx) {
        Ov002CardWord *row = data_ov002_022cf16c.players[b0].extra;
        Ov002Player *base = &data_ov002_022cf16c.players[b0];
        do {
            int id = row->id;
            if ((int)Card_GetLevel(id) <= 5 && func_02031684(id) != 0 && func_ov002_021ca3f0(player, id) != 0 && func_02030b84(id) != 0) {
                Ov002_AddToCardList(player, EXTRA_DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->extraCount);
    }
}

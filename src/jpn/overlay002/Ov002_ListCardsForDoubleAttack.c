#include "game/ov002_areas.h"

extern char data_ov002_022cf08c[];
extern char data_ov002_022ce1a8[];

extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int cat);
extern int func_ov002_021c37e4(int side, int copy);
extern int Ov002_CountFittingSlotsOf(void *effect, int player);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

struct Ov002RowSlotAt120 {
    unsigned int id : 13;
    unsigned int flag : 1;
    unsigned int _unused : 8;
    unsigned int category : 8;
    unsigned int _unused2 : 2;
};

void Ov002_ListCardsForDoubleAttack(int player, int unused1, int idx) {
    int *p = (int *)(data_ov002_022cf08c + (player & 1) * 0x868);
    p = (int *)((char *)p + 0x120);
    struct Ov002RowSlotAt120 *entry = (struct Ov002RowSlotAt120 *)&p[idx];
    int catArg = entry->category * 2 + entry->flag;

    if (Card_IsMonster(entry->id) == 0) {
        return;
    }
    if (Ov002_GoesToGrave(catArg) == 0) {
        return;
    }
    int result = func_ov002_021c37e4(player, catArg);
    *(short *)(*(char **)(data_ov002_022ce1a8 + 0x48c) + 0xc) = (short)result;
    if (Ov002_CountFittingSlotsOf(*(void **)(data_ov002_022ce1a8 + 0x48c), player) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, idx);
}

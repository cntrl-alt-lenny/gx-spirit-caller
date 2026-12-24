#include "game/ov002_duel.h"

typedef struct { u32 low:13; u32 side:1; u32 middle:8; u32 index:8; u32 high:2; } Entry;

extern void func_ov002_021ae400(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern void func_ov002_02259ee8(int arg0, int arg1, int arg2, int arg3);

void func_ov002_02258500(int unused, int player, int arg)
{
    Entry *a, *b, *c;
    switch (data_ov002_022cf16c.actionState) {
    case 0:
        func_ov002_021ae400(player, 0x114);
        data_ov002_022cf16c.actionState++;
        break;
    case 1:
        Ov002_OpenCardList(player, 6, 0xfffe, arg);
        data_ov002_022cf16c.actionState++;
        break;
    case 2:
        a = (Entry *)Ov002_GetChosenListCard();
        b = (Entry *)Ov002_GetChosenListCard();
        c = (Entry *)Ov002_GetChosenListCard();
        func_ov002_02259ee8(player, arg, a->low, c->index * 2 + b->side);
        data_ov002_022cf16c.selectionDone = 0;
        break;
    }
}

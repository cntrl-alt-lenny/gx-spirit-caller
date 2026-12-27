#include "game/ov002_choice_ids.h"

struct Obj {
    unsigned short id;
    unsigned short side : 1;
    unsigned short pad : 5;
    unsigned short kind : 6;
    unsigned short rest : 4;
};
extern char data_ov002_022ce1a8[];
extern char data_ov002_022cf1a8[];
extern char data_ov002_022cdba8[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummonExceptSource(int arg0, int arg1);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226af64(int player);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveDarkMagicCurtain(struct Obj *p) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (Ov002_CanSpecialSummonExceptSource(p->side, p->id) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(p->side) == 0) return 0;
        if (p->kind != 0x23) {
            if ((*(unsigned int *)(data_ov002_022cf1a8 + (p->side & 1) * 0x868) >> 16) & 1) return 0;
        }
        if (Ov002_ListCards(p->side, p->id, 0) != 0) return 0x7f;
        Ov002_ShowPrompt(p->side, MSG_NO_DECK_TARGET);
        return 0x7e;
    case 0x7f:
        func_ov002_0227acc8(p->side, data_ov002_022cdba8, 1, 0);
        return 0x7d;
    case 0x7e:
        func_ov002_0226af64(1 - p->side);
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(p->side);
        return 0x7c;
    }
    return 0;
}

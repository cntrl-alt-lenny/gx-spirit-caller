#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Arg { unsigned short id; unsigned short side:1; unsigned short rest:15; };
struct Global { char pad[0x5a8]; int state; };
struct Record { unsigned int card:13; unsigned int bit:1; unsigned int pad:8; unsigned int value:8; unsigned int top:2; };
extern struct Global data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_AskForCardPosition(int text, unsigned int copy, unsigned int faceUp);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_TryDestroyFirstTarget(void *self);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0227ab74(int player, struct Record *card, int faceUp, int position,
        unsigned int sourceAndFlags);
int Ov002_ResolveDestroyThenPlaceListChoice(struct Arg *p) {
    struct Record *r;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        return Ov002_TryDestroyFirstTarget(p) != 0 ? 0x7f : 0;
    case 0x7f:
        if (Ov002_CountFreeMonsterZones(1 - p->side) == 0) return 0;
        if (Ov002_CanSpecialSummon(p->side) == 0) return 0;
        if (Ov002_ListCards(p->side, p->id, 0) == 0) return 0;
        Ov002_ShowPrompt(p->side, 0xf0);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(p->side, LIST_CHOOSE_ONE, p->id, 0);
        return 0x7d;
    case 0x7d:
        if (data_ov002_022cd664[p->side] == 1) {
            data_ov002_022cf08c.dialogResult = 0;
        } else {
            r = (struct Record *)Ov002_GetChosenListCard();
            Ov002_AskForCardPosition(0xf7, ((struct Record *)Ov002_GetChosenListCard())->value * 2 + r->bit, 1);
        }
        return 0x7c;
    case 0x7c:
        func_ov002_0227ab74(1 - p->side, (struct Record *)Ov002_GetChosenListCard(), 1, data_ov002_022cf08c.dialogResult, ((unsigned int)p->id << 16) | 0x10);
        break;
    }
    return 0;
}

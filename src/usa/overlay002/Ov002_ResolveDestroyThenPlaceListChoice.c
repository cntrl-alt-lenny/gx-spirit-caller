#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct Global { char pad[0x5a8]; int state; };
struct Record { unsigned int card:13; unsigned int bit:1; unsigned int pad:8; unsigned int value:8; unsigned int top:2; };
extern struct Global gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_AskForCardPosition(int text, unsigned int copy, unsigned int faceUp);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_StartSpecialSummon(int player, struct Record *card, int faceUp, int position,
        unsigned int sourceAndFlags);
int Ov002_ResolveDestroyThenPlaceListChoice(Ov002Effect *p) {
    struct Record *r;
    switch (gOv002_Chain.state) {
    case 0x80:
        return Ov002_TryDestroyFirstTarget(p) != 0 ? 0x7f : 0;
    case 0x7f:
        if (Ov002_CountFreeMonsterZones(1 - p->player) == 0) return 0;
        if (Ov002_CanSpecialSummon(p->player) == 0) return 0;
        if (Ov002_ListCards(p->player, p->id, 0) == 0) return 0;
        Ov002_ShowPrompt(p->player, 0xf0);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(p->player, LIST_CHOOSE_ONE, p->id, 0);
        return 0x7d;
    case 0x7d:
        if (gOv002_PlayerTypes[p->player] == 1) {
            gOv002_Duel.dialogResult = 0;
        } else {
            r = (struct Record *)Ov002_GetChosenListCard();
            Ov002_AskForCardPosition(0xf7, ((struct Record *)Ov002_GetChosenListCard())->value * 2 + r->bit, 1);
        }
        return 0x7c;
    case 0x7c:
        Ov002_StartSpecialSummon(1 - p->player, (struct Record *)Ov002_GetChosenListCard(), 1, gOv002_Duel.dialogResult, ((unsigned int)p->id << 16) | 0x10);
        break;
    }
    return 0;
}

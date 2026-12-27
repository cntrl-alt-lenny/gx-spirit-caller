#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Arg { unsigned short id; unsigned short side:1; unsigned short pad:13; unsigned short other:1; unsigned short top:1; };
struct Global { char pad[0x5a8]; int state; };
struct Record { unsigned int card:13; unsigned int bit:1; unsigned int pad:8; unsigned int value:8; unsigned int top:2; };
extern struct Global data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern int *Ov002_GetChosenListCard(void);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Arg *effect, int unused1);
extern int Ov002_GetCardListArgument(struct Arg *self);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226af64(int player);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveSummonOrAddDeckChoice(struct Arg *p, int unused) {
    int side = p->side ^ p->other;
    struct Record *r;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_ListCards(side, p->id, Ov002_GetCardListArgument(p)) == 0) {
            Ov002_ShowPrompt(side, MSG_NOTHING_TO_ADD);
            return 0x78;
        } else {
            Ov002_ShowPrompt(side, MSG_LIST_TARGET);
            return 0x7e;
        }
    case 0x7e:
        Ov002_OpenCardList(side, LIST_CHOOSE_ONE, p->id, Ov002_GetCardListArgument(p));
        return 0x7d;
    case 0x7d:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(p, unused) != 0 && func_ov002_021ca360(side, ((struct Record *)Ov002_GetChosenListCard())->card) != 0) {
            if (data_ov002_022cd664[side] == 1) {
                data_ov002_022cf08c.dialogResult = ((struct Record *)Ov002_GetChosenListCard())->card == 0x18aa;
            } else {
                r = (struct Record *)Ov002_GetChosenListCard();
                Ov002_AskYesNoAboutCard(0x35, ((struct Record *)Ov002_GetChosenListCard())->value * 2 + r->bit);
            }
            return 0x7c;
        } else {
            data_ov002_022cf08c.dialogResult = 0;
            return 0x7c;
        }
    case 0x7c:
        if (data_ov002_022cf08c.dialogResult != 0) {
            func_ov002_0227acc8(side, Ov002_GetChosenListCard(), 1, (unsigned int)p->id << 16);
        } else {
            Ov002_AddDeckCardToHand(side, Ov002_GetChosenListCard());
        }
        return 0x64;
    case 0x78:
        func_ov002_0226af64(1 - side);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(side);
        return 0;
    }
    return 0;
}

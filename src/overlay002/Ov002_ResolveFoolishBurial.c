#include "game/ov002_choice_ids.h"

struct Card { unsigned short id; unsigned short side : 1; unsigned short rest : 15; };
struct State { char pad[0x5a8]; int mode; };
struct Packed { unsigned int low : 13; unsigned int flag : 1; unsigned int middle : 8; unsigned int index : 8; unsigned int high : 2; };
extern struct State gOv002_Chain;
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
struct Ov002CardWord;
extern struct Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int arg2);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_RecordEvent(int event, unsigned int details);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);
int Ov002_ResolveFoolishBurial(struct Card *c) {
    struct Packed *p;
    switch (gOv002_Chain.mode) {
    case 0x80:
        if (Ov002_ListCards(c->side, c->id, 0) == 0) {
            Ov002_ShowPrompt(c->side, MSG_NO_DECK_TARGET);
            return 0x7e;
        } else {
            Ov002_OpenCardList(c->side, LIST_CHOOSE_ONE, c->id, 0);
            return 0x7f;
        }
    case 0x7f:
        p = (struct Packed *)Ov002_GetChosenListCard();
        Ov002_QueueRemoveFromPlayOrSendToGrave(c->side, ((struct Packed *)Ov002_GetChosenListCard())->index * 2 + p->flag, 0);
        return 0x7d;
    case 0x7e:
        Ov002_RequestShowOtherDeck(1 - c->side);
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(c->side);
        Ov002_RecordEvent(0x24, 0);
        return 0;
    }
    return 0;
}

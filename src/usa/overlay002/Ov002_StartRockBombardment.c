#include "game/ov002_choice_ids.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 count; } Self;
typedef struct { u32 low:13; u32 flag:1; u32 mid:8; u32 value:8; u32 high:2; } Packed;
extern struct { char pad[0x5b4]; int state; } gOv002_Chain;
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
struct Ov002CardWord;
extern struct Ov002CardWord *Ov002_GetChosenListCard(void);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int arg2);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);
int Ov002_StartRockBombardment(Self *self) {
    Packed *p;
    switch (gOv002_Chain.state) {
    case 0:
        if (Ov002_CountListableCards(self->player, self->id, 0) == 0) {
            Ov002_ShowPrompt(self->player, MSG_NO_DECK_TARGET);
            gOv002_Chain.state = 5;
            return 0;
        }
        Ov002_OpenCardList(self->player, LIST_CHOOSE_ONE, self->id, 0);
        gOv002_Chain.state++;
        return 0;
    case 1:
        p = (Packed *)Ov002_GetChosenListCard();
        Ov002_QueueRemoveFromPlayOrSendToGrave(self->player, ((Packed *)Ov002_GetChosenListCard())->value * 2 + p->flag, 0);
        self->count = 500;
        gOv002_Chain.state = 10;
        return 0;
    case 5:
        Ov002_RequestShowOtherDeck(1 - self->player);
        self->count = 0;
        gOv002_Chain.state = 10;
        return 0;
    case 10:
        Ov002_QueueDeckShuffle(self->player);
        break;
    }
    return 1;
}

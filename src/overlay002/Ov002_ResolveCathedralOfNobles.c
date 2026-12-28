#include "game/ov002_choice_ids.h"

struct Card { unsigned short id; unsigned short side : 1; unsigned short rest : 15; };
struct State { char pad[0x5a8]; int mode; };
extern struct State gOv002_Chain;
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
struct Ov002CardWord;
extern struct Ov002CardWord *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);
struct Ov002CardWord;
extern void Ov002_StartSpecialSummonAskPosition(int player, struct Ov002CardWord *card, int faceUp,
        int sourceAndFlags);
int Ov002_ResolveCathedralOfNobles(struct Card *self) {
    switch (gOv002_Chain.mode) {
    case 0x80:
        if (Ov002_CountFreeMonsterZones(self->side) == 0) return 0;
        if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
        if (Ov002_ListCards(self->side, self->id, 0) == 0) {
            Ov002_ShowPrompt(self->side, MSG_NO_DECK_TARGET);
            return 0x6e;
        } else {
            Ov002_ShowPrompt(self->side, MSG_SUMMON_MONSTERS);
            return 0x7f;
        }
    case 0x7f:
        Ov002_OpenCardList(self->side, LIST_CHOOSE_ONE, self->id, 0);
        return 0x7e;
    case 0x7e:
        Ov002_StartSpecialSummonAskPosition(self->side, Ov002_GetChosenListCard(), 1, 0);
        return 0x64;
    case 0x6e:
        Ov002_QueueSetHandOpen(self->side, 1);
        return 0x6d;
    case 0x6d:
        Ov002_RequestShowOtherDeck(1 - self->side);
        return 0x6c;
    case 0x6c:
        Ov002_QueueSetHandOpen(self->side, 0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(self->side);
        return 0;
    }
    return 0;
}


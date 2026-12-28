#include "../game/ov002_chain.h"
#include "game/ov002_choice_ids.h"

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card,
        int faceUp, int sourceAndFlags);

int Ov002_ResolveSummonTwoDeckChoices(Ov002Effect *self) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->player) == 0) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(self->player) < 2) {
            return 0;
        }
        if (Ov002_ListCards(self->player, self->id, 0) < 2) {
            Ov002_ShowPrompt(self->player, MSG_NOTHING_TO_ADD);
            return 0x6e;
        } else {
            Ov002_ShowPrompt(self->player, MSG_SUMMON_MONSTERS);
            return 0x7f;
        }
    case 0x7f:
        Ov002_OpenCardList(self->player, LIST_CHOOSE_TWO, self->id, 0);
        return 0x7d;
    case 0x7d:
        self->targets[0] = 0;
        self->targets[1] = gOv002_Duel.dialogResult;
        Ov002_BeginEventGroup();
        return 0x7c;
    case 0x7c:
        if (self->targets[0] < self->targets[1]) {
            Ov002CardWord *card = Ov002_GetListCardByOrder(self->targets[0] + 1);
            Ov002_StartSpecialSummonAskPosition(self->player, card, 1, self->id << 16);
            self->targets[0]++;
            return 0x7c;
        }
        Ov002_EndEventGroup();
        return 0x64;
    case 0x6e:
        Ov002_RequestShowOtherDeck(1 - self->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    }
    return 0;
}

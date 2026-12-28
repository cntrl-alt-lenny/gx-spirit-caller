#include "../game/ov002_effect.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct State { char pad[0x5a8]; int state; int selected; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern Ov002CardWord *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_GetCardListArgument(Ov002Effect *self);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveDesFrog(Ov002Effect *self, Ov002Effect *arg) {
    int side = self->player ^ self->swapPlayer;
    int n;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) == 0) return 0;
        n = Ov002_CountInGrave(side, 0x1919);
        gOv002_Chain.selected = n;
        if (n >= Ov002_CountFreeMonsterZonesFor(self, side))
            n = Ov002_CountFreeMonsterZonesFor(self, side);
        gOv002_Chain.selected = n;
        if (n == 0) return 0;
        if (Ov002_ListCards(side, self->id, Ov002_GetCardListArgument(self)) == 0) {
            Ov002_ShowPrompt(side, MSG_NO_SUMMON);
            return 0x78;
        }
        Ov002_ShowPrompt(side, MSG_SUMMON_MONSTERS);
        return 0x7f;
    case 0x7f:
        n = gOv002_Chain.selected;
        if (n >= 0x20) n = 0x20;
        Ov002_OpenCardList(side, n + LIST_ADJUSTED_BASE, self->id, Ov002_GetCardListArgument(self));
        return 0x7e;
    case 0x7e:
        Ov002_BeginEventGroup();
        self->targets[0] = gOv002_Duel.dialogResult;
        gOv002_Chain.selected = 0;
        return 0x7d;
    case 0x7d:
        if (gOv002_Chain.selected < self->targets[0]) {
            Ov002_StartSpecialSummonAskPosition(side, Ov002_GetListCardByOrder(gOv002_Chain.selected + 1), 1, self->id << 16);
            gOv002_Chain.selected++;
            return 0x7d;
        }
        Ov002_EndEventGroup();
        return 0x64;
    case 0x78:
        Ov002_QueueSetHandOpen(side, 1);
        return 0x77;
    case 0x77:
        Ov002_RequestShowOtherDeck(1 - side);
        return 0x76;
    case 0x76:
        Ov002_QueueSetHandOpen(side, 0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(side);
        return 0;
    }
    return 0;
}

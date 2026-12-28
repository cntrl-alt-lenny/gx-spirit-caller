#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

typedef struct {
    u16 w0;
    u16 bit0:1;
    u16 pad1:13;
    u16 bit14:1;
    u16 pad15:1;
    u16 pad4[2];
    u16 count;
} S021ff3bc;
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
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
extern int Ov002_GetCardListArgument(S021ff3bc *self);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestShowOtherDeck(int player);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveDesFrog(S021ff3bc *self, struct Ov002Effect *arg) {
    int side = self->bit0 ^ self->bit14;
    int n;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg) == 0) return 0;
        n = Ov002_CountInGrave(side, 0x1919);
        gOv002_Chain.selected = n;
        if (n >= Ov002_CountFreeMonsterZonesFor(self, side))
            n = Ov002_CountFreeMonsterZonesFor(self, side);
        gOv002_Chain.selected = n;
        if (n == 0) return 0;
        if (Ov002_ListCards(side, self->w0, Ov002_GetCardListArgument(self)) == 0) {
            Ov002_ShowPrompt(side, MSG_NO_SUMMON);
            return 0x78;
        }
        Ov002_ShowPrompt(side, MSG_SUMMON_MONSTERS);
        return 0x7f;
    case 0x7f:
        n = gOv002_Chain.selected;
        if (n >= 0x20) n = 0x20;
        Ov002_OpenCardList(side, n + LIST_ADJUSTED_BASE, self->w0, Ov002_GetCardListArgument(self));
        return 0x7e;
    case 0x7e:
        Ov002_BeginEventGroup();
        self->count = gOv002_Duel.dialogResult;
        gOv002_Chain.selected = 0;
        return 0x7d;
    case 0x7d:
        if (gOv002_Chain.selected < self->count) {
            func_ov002_0227acc8(side, Ov002_GetListCardByOrder(gOv002_Chain.selected + 1), 1, self->w0 << 16);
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

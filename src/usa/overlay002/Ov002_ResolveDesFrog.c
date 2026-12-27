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
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern u32 *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CountFreeMonsterZonesFor(int unused_a, int b);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern int Ov002_GetCardListArgument(S021ff3bc *self);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226af64(int player);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveDesFrog(S021ff3bc *self, int arg) {
    int side = self->bit0 ^ self->bit14;
    int n;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) == 0) return 0;
        n = Ov002_CountInGrave(side, 0x1919);
        data_ov002_022ce1a8.selected = n;
        if (n >= Ov002_CountFreeMonsterZonesFor((int)self, side))
            n = Ov002_CountFreeMonsterZonesFor((int)self, side);
        data_ov002_022ce1a8.selected = n;
        if (n == 0) return 0;
        if (Ov002_ListCards(side, self->w0, Ov002_GetCardListArgument(self)) == 0) {
            Ov002_ShowPrompt(side, MSG_NO_SUMMON);
            return 0x78;
        }
        Ov002_ShowPrompt(side, MSG_SUMMON_MONSTERS);
        return 0x7f;
    case 0x7f:
        n = data_ov002_022ce1a8.selected;
        if (n >= 0x20) n = 0x20;
        Ov002_OpenCardList(side, n + LIST_ADJUSTED_BASE, self->w0, Ov002_GetCardListArgument(self));
        return 0x7e;
    case 0x7e:
        func_ov002_021e2a4c();
        self->count = data_ov002_022cf08c.dialogResult;
        data_ov002_022ce1a8.selected = 0;
        return 0x7d;
    case 0x7d:
        if (data_ov002_022ce1a8.selected < self->count) {
            func_ov002_0227acc8(side, Ov002_GetListCardByOrder(data_ov002_022ce1a8.selected + 1), 1, self->w0 << 16);
            data_ov002_022ce1a8.selected++;
            return 0x7d;
        }
        func_ov002_021e2b6c();
        return 0x64;
    case 0x78:
        Ov002_QueueSetHandOpen(side, 1);
        return 0x77;
    case 0x77:
        func_ov002_0226af64(1 - side);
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

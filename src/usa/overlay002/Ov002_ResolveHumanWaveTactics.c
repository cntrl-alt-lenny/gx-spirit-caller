#include "game/ov002_choice_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

typedef struct {
    u16 w0;
    u16 bit0 : 1;
    u16 pad1 : 13;
    u16 bit14 : 1;
    u16 pad15 : 1;
    u16 pad4[2];
    u16 count;
} S021ff3bc;
struct State { char pad[0x5a8]; int state; int index; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);
extern u32 *Ov002_GetListCardByOrder(int order);
extern int Ov002_CountSlotEffects(int player, int slot, int effectId);
extern int Ov002_FindInDeck(int side, int copy);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern void Ov002_DestroyDeckCard(int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern int Ov002_ListCards(int player, int card, int filter);
extern void func_ov002_0226af64(int player);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveHumanWaveTactics(S021ff3bc *self, int arg1) {
    int n;
    S021ff3bc *p = self;
    u32 *entry;
    n = Ov002_CountSlotEffects(p->bit0, PLAYER_EFFECTS, p->w0);
    switch (data_ov002_022ce1a8.state) {
    case 128:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(p, arg1) == 0) return 0;
        if (Ov002_ListCards(p->bit0, p->w0, 0) == 0) {
            Ov002_ShowPrompt(p->bit0, MSG_NO_DECK_TARGET);
            return 100;
        } else {
            Ov002_ShowPrompt(p->bit0, MSG_SUMMON_FROM_DECK);
            return 127;
        }
    case 127:
        n = n < 32 ? n : 32;
        Ov002_OpenCardList(p->bit0, n + 6, p->w0, 0);
        return 126;
    case 126:
        data_ov002_022ce1a8.index = 0;
        n = data_ov002_022cf08c.dialogResult;
        p->count = n;
        func_ov002_021e2a4c();
        return 125;
    case 125:
        if (data_ov002_022ce1a8.index < p->count) {
            if (Ov002_CountFreeMonsterZones(p->bit0) != 0) {
                entry = Ov002_GetListCardByOrder(data_ov002_022ce1a8.index + 1);
                func_ov002_0227acc8(p->bit0, entry, 1, p->w0 << 16);
            } else {
                entry = Ov002_GetListCardByOrder(data_ov002_022ce1a8.index + 1);
                n = Ov002_FindInDeck(p->bit0, (((*Ov002_GetListCardByOrder(data_ov002_022ce1a8.index + 1) << 2) >> 24) * 2) + ((*entry << 18) >> 31));
                Ov002_DestroyDeckCard(p->bit0, n, 0);
            }
            data_ov002_022ce1a8.index++;
            return 125;
        }
        func_ov002_021e2b6c();
        return p->count < n ? 100 : 99;
    case 100:
        func_ov002_0226af64(1 - p->bit0);
        return 99;
    case 99:
        Ov002_QueueDeckShuffle(p->bit0);
        return 0;
    }
    return 0;
}

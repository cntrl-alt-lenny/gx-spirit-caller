#include "game/ov002_areas.h"

typedef unsigned int u32;
typedef int s32;
struct Input { unsigned short card; unsigned short player:1; unsigned short rest:15; };
extern struct { char pad[0x5a8]; int state; } data_ov002_022ce288;
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern s32 Ov002_FindInHand(u32 a, u32 b);
extern void Ov002_QueueUpdateEffectNodeToClear(int arg0, int arg1, int unused2, int unused3);
extern void Ov002_DiscardHandCard(int arg0, int arg1, int arg2);
extern int Ov002_QueueDrawCards(int player, int count, int reason);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
int Ov002_ResolveHirosShadowScout(struct Input *p) {
    int card, idx, result;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        Ov002_QueueDrawCards(1-p->player, 3, p->card);
        return 0x7f;
    case 0x7f:
        result = Ov002_SlotHasEffect(1-p->player, PLAYER_EFFECTS, p->card);
        if (!result) return 0;
        func_ov002_021e2b3c();
        return 0x7e;
    case 0x7e:
        card = Ov002_GetSlotEffectValue(1-p->player, PLAYER_EFFECTS, p->card);
        idx = Ov002_FindInHand(1-p->player, card);
        if (card > 0 && idx >= 0) {
            Ov002_DiscardHandCard((1-p->player), idx, 1);
            Ov002_QueueUpdateEffectNodeToClear(1-p->player, PLAYER_EFFECTS, p->card, card);
            return 0x7e;
        }
        func_ov002_021e2c5c();
        return 0;
    }
    return 0;
}


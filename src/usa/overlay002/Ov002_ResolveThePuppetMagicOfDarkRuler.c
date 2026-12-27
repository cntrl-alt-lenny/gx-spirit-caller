#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; u16 f4; u16 low:8; u16 count:8; u16 masks[2]; u16 cost; u16 saved; };
struct State { char pad[0x5a8]; int state; int count; };
struct Node0223def4 { char pad[8]; u16 arr8[5]; u16 f18; };
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct Self0220e650;
extern struct State data_ov002_022ce1a8;

extern unsigned int Card_GetLevel(int id);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_FindCard(int copy);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CanSpecialSummon(int a);
extern void func_ov002_021d864c(int player, int area);
extern int Ov002_RemoveSlotsFromPlay(int a, int b, int c);
extern int Ov002_EffectFitsUnmarkedSlot(void *effect, int player, int slot);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern int Ov002_TrySummonSingleGraveTarget(struct Self0220e650 *self);
extern int Ov002_GetTargetCopy(struct Node0223def4 *effect, int index);
extern int Ov002_CountFittingSlots(void *effect);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
int Ov002_ResolveThePuppetMagicOfDarkRuler(struct Self *self, int unused1) {
    int key;
    int side;
    int slot;
    int packed;
    unsigned int kind;
    unsigned int index;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_CanSpecialSummon(self->side) == 0) return 0;
        if (self->count == 1) {
            key = Ov002_GetTargetCopy((struct Node0223def4 *)self, 0);
            packed = Ov002_FindCard(key);
            kind = ((u16)packed >> 8) & 0xff;
            index = (u16)((u32)packed >> 16);
            if (kind == GRAVE && func_ov002_021c3304(self->side, self->side, index) != 0) {
                self->cost = Card_GetLevel(data_ov002_022cf08c.records[key].id);
                self->saved = self->masks[0];
                if (Ov002_CountFittingSlots(self) != 0) return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        self->masks[1] = 0;
        self->masks[0] = 0;
        Ov002_ShowPrompt(self->side, 0x46);
        return 0x7e;
    case 0x7e:
        if (Ov002_CountSlotsWhere(self, Ov002_EffectFitsUnmarkedSlot) == 0) return 0x7c;
        Ov002_StartSlotSelection(self->side, self->id, (int)Ov002_EffectFitsUnmarkedSlot);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            side = data_ov002_022cf08c.selectedPlayer;
            slot = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            self->masks[side] |= 1 << slot;
            self->cost -= Ov002_GetSlotLevel(side, slot);
            func_ov002_021d864c(side, slot);
            if (--data_ov002_022ce1a8.count != 0) return 0x7e;
            return 0x7c;
        }
        return 0x7e;
    case 0x7c:
        Ov002_RemoveSlotsFromPlay((int)self, self->masks[0] | (self->masks[1] << 16), 0);
        return 0x7b;
    case 0x7b:
        if (Ov002_CanActivateSpecialSummonWithFreeZone((S021ff3bc *)self, unused1) != 0) {
            self->masks[0] = self->saved;
            Ov002_TrySummonSingleGraveTarget((struct Self0220e650 *)self);
        }
        break;
    }
    return 0;
}

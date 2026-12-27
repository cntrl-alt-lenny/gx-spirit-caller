#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; char pad[8]; u16 mode; };
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { char pad[6]; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
struct State { char pad[0x5a8]; int state, slot, flag; };
struct Player { int pad, side; };
extern struct State data_ov002_022ce1a8;
extern struct Player data_ov002_022cd65c;

extern void Ov002_AddToDuelRecord(int id, int amount);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueLinkSlots(int flag, int, int, int mode);
extern int func_ov002_021dec64(int arg0, int arg1, int arg2, int arg3, int arg4);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        unsigned sourceAndFlags);
int Ov002_ResolveFormationUnion(struct Self *self) {
    int pair, a, b, c, d;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        switch (self->mode) {
        case 1:
        case 3:
            if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0 &&
                Ov002_IsTargetStillThere((struct Node *)self, 1, 0) != 0) {
                pair = Ov002_GetTargetSlot((struct node *)self, 0);
                a = (u8)pair;
                b = ((int)(u16)pair >> 8) & 0xff;
                pair = Ov002_GetTargetSlot((struct node *)self, 1);
                c = (u8)pair;
                d = ((int)(u16)pair >> 8) & 0xff;
                self->mode = 1;
                if (Ov002_EffectStillFitsSlot((int)self, a, b) == 0) return 0;
                self->mode = 3;
                if (Ov002_EffectStillFitsSlot((int)self, c, d) == 0) return 0;
                data_ov002_022ce1a8.flag = Ov002_SlotHasEffect(a, b, 0xfb6);
                data_ov002_022ce1a8.slot = Ov002_FindFreeSpellZone(self->side);
                if (data_ov002_022ce1a8.slot >= 0) {
                    func_ov002_021dec64((int)self, a, b, a, data_ov002_022ce1a8.slot);
                    Ov002_QueueLinkSlots(self->side, (u16)((u8)a | ((u8)data_ov002_022ce1a8.slot << 8)), (u16)((u8)c | ((u8)d << 8)), 11);
                    if (self->side == data_ov002_022cd65c.side) Ov002_AddToDuelRecord(0x30, 1);
                    return 0x7f;
                }
            }
            break;
        case 2:
            if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
                pair = Ov002_GetTargetSlot((struct node *)self, 0);
                a = (u8)pair;
                b = ((int)(u16)pair >> 8) & 0xff;
                if (Ov002_EffectStillFitsSlot((int)self, a, b) != 0) {
                    data_ov002_022ce1a8.flag = Ov002_SlotHasEffect(a, b, 0xfb6);
                    data_ov002_022ce1a8.slot = Ov002_FindFreeMonsterZone(self->side);
                    if (data_ov002_022ce1a8.slot >= 0 && Ov002_CanSpecialSummon(self->side) != 0) {
                        func_ov002_0227ab74(self->side, &data_ov002_022cf08c.players[a & 1].slots[b].card, 1, 0, 0);
                        return 0x7f;
                    }
                }
            }
            break;
        }
        return 0;
    case 0x7f:
        if (data_ov002_022ce1a8.flag != 0) Ov002_QueueAddSlotEffect(self->side, data_ov002_022ce1a8.slot, 0xfb6, 2, 0);
        return 0;
    }
    return 0;
}

#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

typedef struct { u16 f_0; u16 f_2; } Self02210104;
typedef struct {
 u16 id;
 u16 side:1; u16 slot:5; u16 kind:6; u16 pad2:4;
 u16 pad4:6; u16 value:9; u16 pad4b:1;
} Obj;

extern int gOv002_Battle[];
extern int Ov002_ResolveLifePointChanges(Self02210104 *effect, int unused1);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueMoveSlot(int source, int destination);
extern void func_ov002_021d5c58(int a, int b, int c);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
int Ov002_ResolveEquipSelfOrChangeLifePoints(Obj *self, int arg1) {
 int idx;
 Ov002CardWord *slot;
 if (self->kind == 2) {
  slot = &data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card;
  if (self->value != slot->index * 2 + slot->player) return 0;
  return Ov002_ResolveLifePointChanges((Self02210104 *)self, arg1);
 }
 idx = Ov002_FindFreeSpellZone(self->side);
 if (idx >= 0) {
  Ov002_QueueMoveSlot((u16)((u8)self->side | ((u8)self->slot << 8)), (u16)((u8)gOv002_Battle[1] | ((u8)idx << 8)));
  func_ov002_021d5c58(self->side, (u16)((u8)gOv002_Battle[1] | ((u8)idx << 8)), (u16)((u8)gOv002_Battle[0] | ((u8)gOv002_Battle[7] << 8)));
  Ov002_QueueAddSlotEffect(gOv002_Battle[1], idx, self->id, 0x21, 0);
 } else {
  Ov002_DestroySlotByCardId(self->side, self->slot, 0, self->id);
 }
 Ov002_QueueCommand(DUEL_CMD_RESUME_BATTLE_AT_STEP_NINE, 0, 0, 0);
 return 0;
}

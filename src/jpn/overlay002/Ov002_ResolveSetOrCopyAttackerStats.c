#include "../game/ov002_duel.h"
#include "game/ov002_core.h"
#include "../game/ov002_effect.h"

extern int gOv002_Battle[];
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_CanTurnMonsterFaceDown(int player);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern void Ov002_TrySetFaceDownDefence(Ov002Effect *effect, int player, int slot);
int Ov002_ResolveSetOrCopyAttackerStats(Ov002Effect *effect) {
 int out[11];
 int side, idx, value;
 Ov002Slot *slot = &gOv002_Duel.players[effect->player & 1].slots[effect->slot];
 if (effect->copy != slot->card.index * 2 + slot->card.player) return 0;
 if (gOv002_Duel.players[effect->player & 1].slots[effect->slot].active == 0) return 0;
 if (effect->event == 5) {
  value = Ov002_GetSlotEffectValue(effect->player, effect->slot, 0x1472);
  side = effect->player;
  if ((unsigned char)value == side && Ov002_CanTurnMonsterFaceDown(side) != 0)
   Ov002_TrySetFaceDownDefence(effect, effect->player, effect->slot);
 } else {
  side = gOv002_Battle[0];
  idx = gOv002_Battle[7];
  if (gOv002_Duel.players[side & 1].slots[idx].card.id != 0 && gOv002_Duel.players[side & 1].slots[idx].active != 0) {
   Ov002_ComputeCardStats(side, idx, (Ov002CardStats *)out);
   value = out[5];
   if (value > 0xffff) value = 0xffff;
   Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3, (u16)value);
   value = out[6];
   if (value > 0xffff) value = 0xffff;
   Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3, (u16)value);
  }
 }
 return 0;
}

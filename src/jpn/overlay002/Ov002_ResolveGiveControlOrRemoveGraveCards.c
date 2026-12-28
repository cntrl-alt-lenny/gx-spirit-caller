#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern void Ov002_QueueAddSlotEffect(
        int player, int slot, unsigned short effectKey, int kindAndParameter, unsigned short value);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern void Ov002_RequestChangeControl(int player, int slot);
extern int Ov002_ResolveRemoveGraveTargets(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveGiveControlOrRemoveGraveCards(Ov002Effect *effect, Ov002Effect *previous) {
 if (effect->event == 6) {
  int player = effect->player;
  int slot = effect->slot;
  int sourceCopy = effect->copy;
  Ov002CardWord *slotCard = &gOv002_Duel.players[player & 1].slots[slot].card;
  if (sourceCopy != slotCard->index * 2 + slotCard->player) {
      return 0;
  }
  Ov002_QueueAddSlotEffect(player, slot, effect->id, 5, (u16)(1-player));
  if (Ov002_CanChangeControl(effect->player, effect->slot, effect->id)) {
   Ov002_RequestChangeControl(effect->player, effect->slot);
  }
 } else {
  return Ov002_ResolveRemoveGraveTargets(effect, previous);
 }
 return 0;
}

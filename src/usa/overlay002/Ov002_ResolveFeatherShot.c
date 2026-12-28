#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int index, int *location);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountMonsters(int player);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveFeatherShot(Ov002Effect *self) {
    int out;
    if (Ov002_IsTargetStillThere(self, 0, &out)) {
        int p = out & 0xff;
        int i = ((unsigned short)out >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, p, i)) {
            Ov002Slot *slot = gOv002_Duel.players[p & 1].slots;
            int v = slot[i].card.index * 2 + slot[i].card.player;
            Ov002_QueueAddSlotEffect(p, i, self->id, 2, (unsigned short)Ov002_CountMonsters(p));
            if (Ov002_SlotHasEffect(p, PLAYER_EFFECTS, 0x195b)) {
                if (v != Ov002_GetSlotEffectValue(p, PLAYER_EFFECTS, 0x195b)) {
                    Ov002_QueueRemoveSlotEffect(p, PLAYER_EFFECTS, self->id, 1);
                    Ov002_AddPlayerEffect(p, self->id, 1, 0);
                }
            } else {
                Ov002_AddPlayerEffect(p, self->id, 1, (unsigned short)v);
            }
        }
    }
    return 0;
}

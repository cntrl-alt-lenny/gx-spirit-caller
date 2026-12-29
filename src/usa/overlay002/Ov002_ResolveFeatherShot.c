#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

int Ov002_ResolveFeatherShot(Ov002Effect *self) {
    int out;
    if (Ov002_IsTargetStillThere(self, 0, &out)) {
        int p = out & 0xff;
        int i = ((unsigned short)out >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, p, i)) {
            Ov002Slot *slot = gOv002_Duel.players[p & 1].slots;
            int v = slot[i].card.index * 2 + slot[i].card.player;
            Ov002_QueueAddSlotEffect(p, i, self->id, 2, (unsigned short)Ov002_CountMonsters(p));
            if (Ov002_SlotHasEffect(p, PLAYER_EFFECTS, FEATHER_SHOT)) {
                if (v != Ov002_GetSlotEffectValue(p, PLAYER_EFFECTS, FEATHER_SHOT)) {
                    Ov002_QueueRemoveSlotEffect(p, PLAYER_EFFECTS, self->id, 1);
                    Ov002_QueueAddPlayerEffect(p, self->id, 1, 0);
                }
            } else {
                Ov002_QueueAddPlayerEffect(p, self->id, 1, (unsigned short)v);
            }
        }
    }
    return 0;
}

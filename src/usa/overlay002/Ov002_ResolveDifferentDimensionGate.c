#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_resolve.h"

extern int Card_IsToken(int id);

/* Two slot effects keep the removed copies with their controller, position and face. When the
 * cards come back, targets[player] is the zone each one goes to, 0xffff for none. */
int Ov002_ResolveDifferentDimensionGate(Ov002Effect *effect) {
    int i;

    if (effect->category == 0) {
        int saved[2] = {0, 0};

        Ov002_BeginEventGroup();
        for (i = 0; i < effect->choiceCount; i++) {
            if (Ov002_IsTargetStillThere(effect, i, 0)) {
                int target = Ov002_GetTargetSlot(effect, i);
                int player = (u8)target;
                int slot = (u8)((u16)target >> 8);

                if (Ov002_EffectStillFitsSlot(effect, player, slot) &&
                        Ov002_RemoveSlotAndKeepEffects(effect, player, slot, 0x2000)) {
                    if (!Card_IsToken(DUEL.players[player & 1].slots[slot].card.id)) {
                        int faceUp = DUEL.players[player & 1].slots[slot].active;
                        int position = DUEL.players[player & 1].slots[slot].value;
                        int controller = Ov002_GetSlotController(player, slot, 1);
                        int copy = DUEL.players[player & 1].slots[slot].card.index * 2 +
                                   DUEL.players[player & 1].slots[slot].card.player;

                        saved[player] = (copy << 3) + (controller << 2) + (position << 1) + faceUp;
                    }
                }
            }
        }
        if (DUEL.players[effect->player & 1].slots[effect->slot].card.index * 2 +
                DUEL.players[effect->player & 1].slots[effect->slot].card.player == effect->copy) {
            int j;

            for (j = 0; j < 2; j++) {
                Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 3,
                        (u16)saved[j]);
            }
        }
        Ov002_EndEventGroup();
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        effect->targets[1] = 0xffff;
        effect->targets[0] = effect->targets[1];
        for (i = 0; i < 2; i++) {
            int player = i ^ effect->player;
            int packed = (u16)(effect->value >> ((1 - player) * 16));
            u32 copy = packed >> 3;
            int position = (packed >> 1) & 1;
            int faceUp = packed & 1;
            int location = Ov002_FindCard(copy);
            int area = (u8)((u16)location >> 8);
            u8 owner = location & 255;

            if (area == REMOVED) {
                effect->targets[player] = Ov002_FindFreeMonsterZone(player);
                {
                    int slot = effect->targets[player];

                    if (slot == 0xffff) {
                        Ov002_QueueMoveCopyRemovedToGrave(owner, copy);
                    } else {
                        Ov002_QueueMoveCopyToSlotWithEffects(
                                owner, REMOVED, copy, player, slot, faceUp, position);
                    }
                }
            }
        }
        return 0x7f;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            int player = i ^ effect->player;

            if (effect->targets[player] != 0xffff) {
                int packed = (u16)(effect->value >> ((1 - player) * 16));
                int copy = packed >> 3;
                int controller = (packed >> 2) & 1;

                if (!Card_IsMonster(DUEL.records[copy].id)) {
                    Ov002_DestroySlotBySourceId(player, effect->targets[player], 0, effect->id);
                } else if (player != controller) {
                    int slot = effect->targets[player];

                    Ov002_QueueSetSlotFlag(player, slot, 0,
                            !(DUEL.players[player & 1].slots[slot].flags & 1));
                }
            }
        }
        return 0;
    }
    return 0;
}

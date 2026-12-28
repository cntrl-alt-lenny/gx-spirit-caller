struct Ov002Effect;
#include "../game/ov002_chain.h"

extern int Ov002_CanActivateEffect(struct Ov002Effect *effect, struct Ov002Effect *context);
extern void Ov002_QueuePackedEffect(int queue, u32 trigger, int copy, u32 value);

/* Use the first event that passes the activation test, or fall back to event zero. */
void Ov002_AppendChainReply(u32 trigger, int copy, void *previous) {
    Ov002Effect effect = {0};
    u32 i;
    u16 player, swapPlayer, category, slot;
    player = (trigger & 0x80000000) >> 31;

    swapPlayer = (trigger & 0x1000000) >> 24;
    category = (trigger & 0xe00000) >> 21;
    slot = (trigger & 0x1f0000) >> 16;
    effect.player = player;
    effect.swapPlayer = swapPlayer;
    effect.category = category;
    effect.slot = slot;
    effect.copyFlags = (effect.copyFlags & 0xffff803f) | ((u32)copy << 23 >> 17);
    effect.id = trigger;
    if (EFFECTS.eventCount != 0) {
        for (i = 0; i < EFFECTS.eventCount; i++) {
            effect.event = EFFECTS.events[i];
            effect.value = EFFECTS.details[i];
            if (Ov002_CanActivateEffect(&effect, previous)) {
                Ov002_QueuePackedEffect(APPEND_REPLY,
                        ((effect.player << 31) & 0x80000000) | ((effect.event << 25) & 0x7e000000) |
                                ((effect.swapPlayer << 24) & 0x1000000) |
                                ((effect.category << 21) & 0xe00000) |
                                ((effect.slot << 16) & 0x1f0000) | effect.id,
                        copy, effect.value);
                return;
            }
        }
    }
    Ov002_QueuePackedEffect(APPEND_REPLY,
            ((effect.player << 31) & 0x80000000) | ((effect.swapPlayer << 24) & 0x1000000) |
                    ((effect.category << 21) & 0xe00000) | ((effect.slot << 16) & 0x1f0000) |
                    effect.id,
            copy, 0);
}

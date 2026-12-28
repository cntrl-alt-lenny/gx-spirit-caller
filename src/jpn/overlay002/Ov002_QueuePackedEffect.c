#include "../game/ov002_chain.h"

/* The duel read through an inner label: 0xcec turn player, 0xd0c link duel. */
extern u8 data_ov002_022d008c[];
extern int gOv002_PlayerTypes[];
enum { REMOTE_PLAYER = 2, LINK_QUEUE_EFFECT = 20 };

extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);
extern int Ov002_FindCopyByCardId(int a, u32 b);
extern int Ov002_AllowsDuplicateTrigger(int id);
extern void Ov002_ClearDuelBytes(void *dst, int size);

/* Adds an effect to the pending list, or with APPEND_REPLY straight to the chain. `trigger` has
 * the card id in bits 0 to 15, slot 16 to 20, category 21 to 23, swapPlayer 24, event 25 to 30
 * and the player in bit 31. A copy of 0 or 1 is looked up by card id. In a link duel on the
 * remote player's turn it is sent to the other console instead. */
void Ov002_QueuePackedEffect(int queue, u32 trigger, int copy, u32 value) {
    int n;
    int i;
    Ov002Effect *scan;
    Ov002Effect *effect;
    u32 id;
    u16 payload[6];
    u16 player, swapPlayer, category, slot, event;

    if ((copy >> 1) == 0) {
        copy = (u16)Ov002_FindCopyByCardId((trigger & 0x80000000) >> 31, (u16)trigger);
    }
    id = trigger & 0xffff;
    if (id == 0) {
        return;
    }
    if (*(int *)(data_ov002_022d008c + 0xd0c) != 0 &&
            gOv002_PlayerTypes[*(int *)(data_ov002_022d008c + 0xcec)] == REMOTE_PLAYER) {
        payload[0] = queue;
        payload[1] = trigger;
        payload[2] = (u32)trigger >> 16;
        payload[3] = value;
        payload[4] = value >> 16;
        payload[5] = copy;
        Ov002_SendLinkMessage(LINK_QUEUE_EFFECT, -1, payload, 12);
        return;
    }
    if (queue != QUEUE_PENDING) {
        effect = LINKS;
        n = EFFECTS.count;
        effect += n;
        EFFECTS.count = n + 1;
    } else {
        scan = EFFECTS.pending;
        for (i = 0; (u32)i < EFFECTS.pendingCount; i++, scan++) {
            if (copy == scan->copy && scan->id == id) {
                if (Ov002_AllowsDuplicateTrigger(scan->id) == 0) {
                    return;
                }
            }
        }
        effect = &EFFECTS.pending[EFFECTS.pendingCount];
        ++EFFECTS.pendingCount;
    }
    Ov002_ClearDuelBytes(effect, sizeof(Ov002Effect));
    effect->id = id;
    player = (trigger & 0x80000000) >> 31;
    effect->player = player;
    swapPlayer = (trigger & 0x1000000) >> 24;
    category = (trigger & 0xe00000) >> 21;
    slot = (trigger & 0x1f0000) >> 16;
    event = (trigger & 0x7e000000) >> 25;
    effect->swapPlayer = swapPlayer;
    effect->category = category;
    effect->slot = slot;
    effect->event = event;
    /* The bitfield form `effect->copy = copy` does not match. */
    effect->copyFlags = (effect->copyFlags & 0xffff803f) | ((u32)copy << 23 >> 17);
    effect->value = value;
}

#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "ov002_core.h"

/* Two views that step along the player's slots together, as the code here needs. */
struct SlotState {
    char pad0[0x6];
    u16 battlePosition;
    u16 faceUp;
    char padA[0x14 - 0xa];
};

struct SlotCard {
    u32 id : 13;
    u32 : 19;
    char pad4[0x10];
};

/* Queues a shuffle of those of the player's Monster slots in the mask that hold a face-down card
 * in Defense Position. Nothing is queued unless at least two of all five slots hold one; the
 * command does nothing with fewer than two in the mask. It carries the duel's random seed. */
void Ov002_QueueShuffleMonsterSlots(unsigned int player, unsigned int mask) {
    int i, count;
    u32 seed;
    struct SlotCard *card;
    struct SlotState *state = (struct SlotState *)(gOv002_Duel + (player & 1) * 0x868);

    seed = *(u32 *)(data_ov002_022d008c + 0xce4); /* the random seed */
    count = 0;
    card = (struct SlotCard *)((char *)state + 0x30); /* slots */
    for (i = 0; i < MONSTER_SLOTS; i++, card++, state++) {
        if (card->id != 0 && *(u16 *)((char *)state + 0x30 + 8) == 0 &&
                *(u16 *)((char *)state + 0x30 + 6) != 0) {
            count++;
        } else {
            mask &= ~(1 << i);
        }
    }
    if (count > 1) {
        Ov002_QueueCommand((u16)((player != 0 ? DUEL_CMD_PLAYER_BIT : 0) |
                DUEL_CMD_SHUFFLE_MONSTER_SLOTS), (u16)seed, (u16)(seed >> 16), (u16)mask);
    }
}

#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

/* Require two eligible face-down defenders across the field. The requested mask
 * can leave fewer than two in the command. */
void Ov002_QueueShuffleMonsterSlots(unsigned int player, unsigned int mask) {
    int i, count;
    u32 seed;
    Ov002Slot *card;
    char *row = ROW_BYTES(player);

    seed = TURN.randomSeed;
    count = 0;
    card = &CURSOR_SLOT(row);
    for (i = 0; i < MONSTER_SLOTS; i++, card++, row += sizeof(Ov002Slot)) {
        if (card->card.id != 0 && CURSOR_SLOT(row).faceUp == 0 &&
                CURSOR_SLOT(row).battlePosition != 0) {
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

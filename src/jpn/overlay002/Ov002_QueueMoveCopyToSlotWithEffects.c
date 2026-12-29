#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

/* As Ov002_QueueMoveCopyToSlot, then gives the slot some of the target player's effects that are
 * stored against this copy. */
void Ov002_QueueMoveCopyToSlotWithEffects(int sourcePlayer, int area, int copy, int targetPlayer,
        int slot, int faceUp, int battlePosition) {
    unsigned side = targetPlayer & 1;
    unsigned index;

    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY_TO_SLOT,
            (u16)((sourcePlayer & 1) | ((unsigned)(area << 27) >> 26) |
                    ((unsigned)(copy << 22) >> 16)),
            (u16)(side | ((unsigned)(slot << 27) >> 26)),
            (u16)((u8)faceUp | ((u8)battlePosition << 8)));
    index = DUEL.players[side].slots[PLAYER_EFFECTS].chain;
    if (index == 0) {
        return;
    }
    do {
        Ov002Node *node = &DUEL.nodes[index];
        unsigned kind = node->kind;

        index = node->next;
        if (kind < FIRST_LINK_KIND) {
            switch (node->effectId) {
            case HORUS_THE_BLACK_FLAME_DRAGON_LV4:
            case 0x17d5:
            case SILENT_SWORDSMAN_LV5:
            case 0x1822:
            case 0x185e:
            case 0x18af:
            case 0x1a1f:
            case 0x1a20:
            case 0x1a21:
            case 0x1ad7:
            case 0x1ad8:
                if (node->value == copy) {
                    Ov002_QueueAddSlotEffect(targetPlayer, slot, node->effectId,
                            (u16)((kind & 15) | ((u8)(node->parameter & 15) << 4)), 0);
                }
                break;
            }
        }
    } while (index != 0);
}

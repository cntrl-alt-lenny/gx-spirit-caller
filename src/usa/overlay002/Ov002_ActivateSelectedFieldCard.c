#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"

void Ov002_ActivateSelectedFieldCard(Ov002Effect *previous) {
    int player = DUEL.selectedPlayer;
    int slot = DUEL.selectedArea + DUEL.selectedIndex;
    u32 wasFaceUp = SLOT(player, slot).faceUp;
    u32 category = 3;

    /* Test activation face up while the flip command is still queued. */
    if (wasFaceUp == 0) {
        category = 0;
        Ov002_QueueFlipCardForActivation(player, slot);
        SLOT(player, slot).faceUp = 1;
    }
    if (previous != 0) {
        Ov002_AppendChainReply((((u32)player << 31) & 0x80000000) |
                                       (((u32)(player != DUEL.selectionPlayer) << 24) & 0x1000000) |
                                       ((category << 21) & 0xe00000) |
                                       (((u32)slot << 16) & 0x1f0000) | (DUEL.selectedId & 0xffff),
                DUEL.selectedCopy & 0xffff, previous);
    } else {
        Ov002_QueueEffectForEvent(
                (((u32)player << 31) & 0x80000000) |
                        (((u32)(player != DUEL.selectionPlayer) << 24) & 0x1000000) |
                        ((category << 21) & 0xe00000) | (((u32)slot << 16) & 0x1f0000) |
                        (DUEL.selectedId & 0xffff),
                DUEL.selectedCopy & 0xffff);
    }
    SLOT(player, slot).faceUp = wasFaceUp;
    DUEL.selectionDone = 0;
}

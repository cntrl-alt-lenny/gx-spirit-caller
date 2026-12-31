#include "../game/ov002_field.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_resolve_moves.h"

/* Destroys the target if it still fits. A face-down target is shown and tested as if face-up,
 * then hidden again if it was not destroyed. */
int Ov002_ResolveRevealAndTestForDestruction(Ov002Effect *effect) {
    int target;
    int player, slot;
    int cardId, fits;

    if (Ov002_IsTargetStillThere(effect, 0, &target)) {
        player = (unsigned char)target;
        slot = (unsigned char)((u16)target >> 8);
        cardId = SLOT(player, slot).card.id;
        if (cardId) {
            if (SLOT(player, slot).faceUp) {
                if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                    Ov002_TryDestroySlot(effect, player, slot);
                }
                return 0;
            }
            Ov002_QueueFlipCardDisplay(player, slot, 1);
            Ov002_QueueSendCardId(player, cardId);
            Ov002_QueueWait(30);
            SLOT(player, slot).faceUp = 1;
            fits = Ov002_EffectStillFitsSlot(effect, player, slot);
            SLOT(player, slot).faceUp = 0;
            if (fits) {
                if (Ov002_TryDestroySlot(effect, player, slot)) {
                    return 0;
                }
            }
            Ov002_QueueFlipCardDisplay(player, slot, 0);
        }
    }
    return 0;
}

#include "../game/ov002_effect_rows.h"

#define FACE_UP (*(u16 *)(gOv002_Duel_SlotActive + playerOffset + slotOffset))

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryDestroySlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueWait(int threshold);

/* Destroys the target if it still fits. A face-down target is shown and tested as if face-up,
 * then hidden again if it was not destroyed. */
int Ov002_ResolveRevealAndTestForDestruction(Ov002Effect *effect) {
    int target;
    int player, slot;
    int cardId, fits;
    int playerOffset, slotOffset;

    if (Ov002_IsTargetStillThere(effect, 0, &target)) {
        player = (unsigned char)target;
        slot = (unsigned char)((u16)target >> 8);
        playerOffset = (player & 1) * PLAYER_BYTES;
        slotOffset = slot * SLOT_BYTES;
        cardId = ((SlotId *)((int)(gOv002_Duel + playerOffset) + slotOffset +
                FIRST_SLOT_OFFSET))->id;
        if (cardId) {
            if (FACE_UP) {
                if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                    Ov002_TryDestroySlot(effect, player, slot);
                }
                return 0;
            }
            Ov002_QueueFlipCardDisplay(player, slot, 1);
            Ov002_QueueSendCardId(player, cardId);
            Ov002_QueueWait(30);
            FACE_UP = 1;
            fits = Ov002_EffectStillFitsSlot(effect, player, slot);
            FACE_UP = 0;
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

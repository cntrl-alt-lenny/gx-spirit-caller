#include "../game/ov002_effect_rows.h"

extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_TryDestroySlot(SourceEffect *self, int player, int idx);
extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern void Ov002_QueueSendCardId(int player, int cardId);
extern void Ov002_QueueWait(int threshold);

int Ov002_ResolveRevealAndTestForDestruction(SourceEffect *effect) {
    int packed;
    int player, slot;
    int idOrFits;
    int playerOffset, slotOffset;

    if (Ov002_IsTargetStillThere(effect, 0, &packed)) {
        player = (unsigned char)packed;
        slot = (unsigned char)((unsigned short)packed >> 8);
        playerOffset = (player & 1) * PLAYER_BYTES;
        slotOffset = slot * SLOT_BYTES;
        idOrFits = ((SlotId *)((int)(data_ov002_022cf08c + playerOffset) + slotOffset +
                FIRST_SLOT_OFFSET))->id;
        if (idOrFits) {
            if (*(unsigned short *)(data_ov002_022cf0c4 + playerOffset + slotOffset)) {
                if (Ov002_EffectStillFitsSlot((int)effect, player, slot)) {
                    Ov002_TryDestroySlot(effect, player, slot);
                }
                return 0;
            }
            Ov002_QueueFlipCardDisplay(player, slot, 1);
            Ov002_QueueSendCardId(player, idOrFits);
            Ov002_QueueWait(30);
            *(unsigned short *)(data_ov002_022cf0c4 + playerOffset + slotOffset) = 1;
            idOrFits = Ov002_EffectStillFitsSlot((int)effect, player, slot);
            *(unsigned short *)(data_ov002_022cf0c4 + playerOffset + slotOffset) = 0;
            if (idOrFits) {
                if (Ov002_TryDestroySlot(effect, player, slot)) {
                    return 0;
                }
            }
            Ov002_QueueFlipCardDisplay(player, slot, 0);
        }
    }
    return 0;
}

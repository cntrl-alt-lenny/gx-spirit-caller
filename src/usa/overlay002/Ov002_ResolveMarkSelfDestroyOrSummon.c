#include "../game/ov002_effects.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveApplySelfSlotEffect(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

/* targets[2] is the step: 1 marks this card, 2 destroys the target, 3 Special Summons card
 * 0x19ed and links it to this card. EFFECTS.targetIndex keeps the new card's zone. */
int Ov002_ResolveMarkSelfDestroyOrSummon(Ov002Effect *effect, Ov002Effect *previous) {
    switch (effect->targets[2]) {
    case 1:
        return Ov002_ResolveApplySelfSlotEffect(effect, previous);
    case 2:
        Ov002_TryDestroyFirstTarget(effect);
        return 0;
    case 3:
        switch (EFFECTS.resolveResult) {
        case 0x80: {
            char *slots = ROW_BYTES(effect->player) + 0x30;
            Ov002CardWord *self = (Ov002CardWord *)(slots + SLOT_OFFSET(effect->slot));

            if (effect->copy != COPY_AT(self)) {
                return 0;
            }
            if (ACTIVE(PLAYER_OFFSET(effect->player), effect->slot) == 0) {
                return 0;
            }
            if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
                return 0;
            }
            if (Ov002_CanSpecialSummon(effect->player) == 0) {
                return 0;
            }
            if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, 0x19ed) == 0) {
                return 0;
            }

            {
                Ov002CardWord card = {0};
                card.id = 0x19ed;
                card.player = effect->player;
                EFFECTS.targetIndex = Ov002_FindFreeMonsterZone(effect->player);
                Ov002_StartSpecialSummonAskPosition(effect->player, &card, 1, (effect->id << 16) |
                        1);
                return 0x7f;
            }
        }
        case 0x7f:
            Ov002_QueueAddSlotEffect(effect->player, effect->slot,
                    (u16)((u8)effect->player | ((u8)EFFECTS.targetIndex << 8)), 6, 0);
            break;
        }
        return 0;
    }
    return 0;
}

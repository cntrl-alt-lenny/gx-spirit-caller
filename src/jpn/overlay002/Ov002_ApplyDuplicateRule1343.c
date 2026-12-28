#include "../game/ov002_effects.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountOtherFaceUpMonstersWithSameId(int player, int slot);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern unsigned int Ov002_DestroySlotsByCardId(int a, int b, int c);
extern void Ov002_QueueShowActiveCardEffects(int player, int cardId);

int Ov002_ApplyDuplicateRule1343(void) {
    int pass, slot;
    int player;

    if ((DUEL.flags & 1) && DUEL.battleStep < 9) {
        return 0;
    }
    for (pass = 0; pass < 2; pass++) {
        player = DUEL.turnPlayer ^ pass;
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, 0x1343)) {
                int source = (u8)player | ((u8)slot << 8);
                int duplicates = 0;
                int targetPlayer, targetSlot;
                for (targetPlayer = 0; targetPlayer < 2; targetPlayer++) {
                    for (targetSlot = 0; targetSlot < MONSTER_SLOTS; targetSlot++) {
                        if (SLOT(targetPlayer, targetSlot).card.id &&
                                SLOT(targetPlayer, targetSlot).faceUp &&
                                !(((SLOT(targetPlayer, targetSlot).flags >> 1) |
                                          (SLOT(targetPlayer, targetSlot).flags >> 2)) &
                                        1) &&
                                !Ov002_CountEnabledSlotLinksById(
                                        targetPlayer, targetSlot, 0x1343)) {
                            if (Ov002_CountOtherFaceUpMonstersWithSameId(
                                        targetPlayer, targetSlot)) {
                                duplicates |= 1 << (targetSlot + targetPlayer * 16);
                            } else {
                                Ov002_QueueAddSlotEffect(targetPlayer, targetSlot, source, 9, 0);
                            }
                        }
                    }
                }
                if (duplicates) {
                    int side = DUEL.turnPlayer ^
                               (Ov002_CountActiveCardsOf(DUEL.turnPlayer, 0x1343, -1) == 0);
                    Ov002_QueueShowActiveCardEffects(-1, 0x1343);
                    Ov002_DestroySlotsByCardId(side, 0x1343, duplicates);
                    return 1;
                }
                return 0;
            }
        }
    }
    return 0;
}

#include "game/ov002_areas.h"

struct SlotId {
    unsigned int id     : 13;
    unsigned int flag13 : 1;
    unsigned int _pad14 : 8;
    unsigned int val8   : 8;
    unsigned int _pad30 : 2;
};

extern void *Ov002_GetCardWord(int player, int area, int index);
struct Ov002CardWord;
extern void Ov002_QueueRemoveFromPlayByHandCopy(int player, struct Ov002CardWord *card, int flags);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);

/* Check the copy removed from the hand for the life point penalty. */
void Ov002_QueueRemoveHandCardAndCheckPenalty(int self, int arg1) {
    if (arg1 < 0)
        return;

    void *node = Ov002_GetCardWord(self, HAND, arg1);
    Ov002_QueueRemoveFromPlayByHandCopy(self, node, 0);

    struct SlotId *slot = (struct SlotId *)node;
    int composite = slot->flag13 + (slot->val8 << 1);

    if (Ov002_SlotHasEffectValue(self, PLAYER_EFFECTS, 0x1379, composite) == 0)
        return;

    Ov002_QueueShowCardEffect(self, 0x1379);
    Ov002_QueueLoseLifePointsByEffect(self, 2000, 0, 0x1379);
}

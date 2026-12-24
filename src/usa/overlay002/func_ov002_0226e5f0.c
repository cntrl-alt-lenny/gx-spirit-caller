#include "../game/ov002_duel.h"

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_SlotHasEffect(int a, int b, int c);
extern int Ov002_GetSlotAttribute(int a, int b);
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_CountListableCards(void *self, int a, int b);
int func_ov002_0226e5f0(int player, int card) {
    int i;
    int one;
    int two;
    Ov002Slot *slot;
    if (Ov002_CanSpecialSummon(player) == 0) return 0;
    if (Ov002_CanRemoveFromGrave(player, player) == 0) return 0;
    if (Ov002_SlotHasEffect(player, 11, 0x14a0) != 0) {
        slot = data_ov002_022cf08c.players[player & 1].slots;
        one = 0; two = 0;
        for (i = 0; i < 5; i++, slot++) {
            if (slot->card.id != 0) {
                switch (Ov002_GetSlotAttribute(player, i)) {
                case 1: one = 1; break;
                case 2: two = 1; break;
                }
            }
        }
        return one != 0 && two != 0;
    } else {
        if (Ov002_CountFreeMonsterZones(player) != 0) {
            if (Ov002_CountListableCards((void *)player, card, 0) > 0 && Ov002_CountListableCards((void *)player, card, 1) > 0) return 1;
            return 0;
        }
        return 0;
    }
}

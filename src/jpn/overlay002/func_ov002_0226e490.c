#include "../game/ov002_duel.h"

extern int func_ov002_0226e37c(int value);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
extern int Ov002_CountListableCards(int self, int arg1, int arg2);

int func_ov002_0226e490(int player, int card) {
    int count = func_ov002_0226e37c(card);
    int flag = Ov002_SlotHasEffect(player, 11, 0x14a0);
    int i;
    Ov002Slot *slot;
    int result;
    if (Ov002_CanSpecialSummon(player) == 0) return 0;
    if (Ov002_CanRemoveFromGrave(player, player) == 0) return 0;
    if (Ov002_CountFreeMonsterZones(player) == 0 && flag == 0) return 0;
    if (flag != 0) {
        slot = data_ov002_022cf08c.players[player & 1].slots;
        for (i = 0; i < 5; i++, slot++) {
            if (slot->card.id != 0) {
                if (card == 0x1466 || card == 0x18b4 || card == 0x19ca) {
                    int value = Ov002_GetSlotType(player, i);
                    result = value == Card_GetType(card);
                } else {
                    result = Ov002_SlotHasAttribute(player, i, Card_GetAttribute(card));
                }
                if (result != 0) {
                    if (--count == 0) return 1;
                }
            }
        }
        return 0;
    } else {
        return Ov002_CountListableCards(player, card, 0) >= count;
    }
}

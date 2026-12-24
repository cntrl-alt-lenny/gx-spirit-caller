#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CountActiveCards(int a);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_CanTributeForSummon(int a, int b, int c);
extern int Ov002_CountsAsTwoTributes(int a, int b, int c, int d);
extern int Ov002_GetSlotType(int player, int slot);
int func_ov002_0226e71c(int player, int card) {
    int i;
    int count = 0;
    int bonus = 0;
    int flag = 0;
    Ov002Slot *slot;
    if (Ov002_CountActiveCards(0x13f2) > 0) return 0;
    slot = data_ov002_022cf08c.players[player & 1].slots;
    for (i = 0; i < 5; i++, slot++) {
        if (slot->card.id != 0 && Ov002_CanTributeForSummon(player, player, i) != 0) {
            int value = Ov002_GetSlotType(player, i);
            if (value == Card_GetType(card)) {
                count++;
                if (Ov002_CountsAsTwoTributes(player, card, player, i) != 0) bonus++;
                if (Ov002_IsZoneUsable(player, i) != 0) flag = 1;
            }
        }
    }
    if (flag == 0 && Ov002_FindFreeMonsterZone(player) == 0) return 0;
    return count + bonus >= 3;
}

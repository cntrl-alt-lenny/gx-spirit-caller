#include "../game/ov002_ai.h"

extern int Ov002_GetSlotAttack(int, int);
extern int Ov002_GetSlotDefense(int, int);

int Ov002_AiRepliesWithTwoProngedAttack(Ov002Effect *effect) {
    int offset;
    int j;
    int maximum = 0;
    int i;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (maximum <= Ov002_GetSlotAttack(effect->player, i)) {
            maximum = Ov002_GetSlotAttack(effect->player, i);
        }
        if (maximum <= Ov002_GetSlotDefense(effect->player, i)) {
            maximum = Ov002_GetSlotDefense(effect->player, i);
        }
    }
    for (j = 0, offset = 0; j < 5; j++, offset += sizeof(Ov002Slot)) {
        if (*(u16 *)((char *)&DUEL + ((1 - effect->player) & 1) * (int)sizeof(Ov002Player) +
                offset + 0x38) != 0) {
            if (Ov002_GetSlotAttack(1 - effect->player, j) > maximum) {
                return 1;
            }
        }
    }
    return 0;
}

#include "../game/ov002_effects.h"

int Ov002_SlotHasEffect(int player, int slot, int effectId) {
    unsigned short head =
            *(unsigned short *)((char *)data_ov002_022cf0c6 + (player & 1) * 0x868 + slot * 20);
    return Ov002_FindEffectNode(head, effectId) != 0;
}

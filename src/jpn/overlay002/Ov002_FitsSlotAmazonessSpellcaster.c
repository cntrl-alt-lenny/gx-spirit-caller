#include "ov002_core.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsAmazoness(int id);

int Ov002_FitsSlotAmazonessSpellcaster(struct Ov002Self *self, int player, int idx) {
    if (idx >= 5)
        return 0;
    int off = (player & 1) * 0x868;
    struct Ov002Slot *slot = (struct Ov002Slot *)((char *)data_ov002_022cf08c + off + 0x30 + idx * 0x14);
    if (slot->id == 0)
        return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + off + idx * 0x14) == 0)
        return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0)
        return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0)
        return 0;
    if (player != self->b0)
        return 1;
    return Card_IsAmazoness(Ov002_GetSlotCardId(player, idx));
}

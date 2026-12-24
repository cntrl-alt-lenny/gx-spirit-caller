#include "../game/ov002_duel.h"

extern int Ov002_EffectFitsSlot(void *player, int bit, int i);
extern int Card_GetLevel(unsigned int val);

int Ov002_AiUsesSpiritualEarthArtKurogane(char *player) {
    int i;
    for (i = 0; i <= 4; i++) {
        int bit0 = ((unsigned int)(*(unsigned short *)(player + 2) << 31)) >> 31;
        if (Ov002_EffectFitsSlot(player, bit0, i)) {
            unsigned int bit = (((unsigned int)(*(unsigned short *)(player + 2) << 31)) >> 31) & 1;
            unsigned int flags = data_ov002_022cf08c.players[bit].slots[i].flags;
            if (((flags >> 0x16) & 1) + ((flags >> 0x17) & 1)) {
                if (Card_GetLevel(data_ov002_022cf08c.players[bit].slots[i].card.id) <= 4) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

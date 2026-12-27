/* Draw without replacement from each set of ten. Each copy uses two bits in the save. */
#include "../game/save_io.h"

extern SavedPack data_021063d8[]; /* gSave.packs */
extern struct {
    char pad00[0xf8];
    u16 level;
} data_0210585c;

extern void func_020a985c(u32 seed); /* seed the generator with the frame number */
extern int func_020a9828(void); /* next value, 0 to 32767 */

static inline void init_weights(int *weights) {
    unsigned int spirit = gSaveState.data.looks;

    weights[0] = 7;
    weights[1] = 2;
    weights[2] = 1;
    spirit = (spirit & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT;
    if (spirit == 14) {
        switch (data_0210585c.level) {
        case 0:
            weights[0] = 6;
            weights[1] = 3;
            weights[2] = 1;
            break;
        case 1:
            weights[0] = 6;
            weights[1] = 2;
            weights[2] = 2;
            break;
        case 2:
            weights[0] = 5;
            weights[1] = 3;
            weights[2] = 2;
            break;
        }
    }
}

void Pack_DrawRarities(int pack) {
    SavedPack *entry;
    int blocks, block, j, drawn, remain;
    int weights[3];
    int rarity, slot;

    if (pack == 0) {
        return;
    }
    func_020a985c(gSharedState.frame);
    entry = &data_021063d8[pack - 1];
    slot = 0;
    entry->rarities[3] = 0;
    entry->rarities[2] = 0;
    entry->rarities[1] = 0;
    entry->rarities[0] = 0;
    blocks = entry->stock / 10;
    for (block = 0; block < blocks; block++) {
        init_weights(weights);
        for (j = 0; j < 10; j++) {
            drawn = 0;
            while (!drawn) {
                rarity = func_020a9828() % 3;
                if (weights[rarity] > 0) {
                    entry->rarities[slot / 16] |= (rarity + 1) << ((slot % 16) * 2);
                    weights[rarity]--;
                    drawn = 1;
                }
            }
            slot++;
        }
    }
    remain = entry->stock - blocks * 10;
    init_weights(weights);
    for (j = 0; j < remain; j++) {
        drawn = 0;
        while (!drawn) {
            rarity = func_020a9828() % 3;
            if (weights[rarity] > 0) {
                entry->rarities[slot / 16] |= (rarity + 1) << ((slot % 16) * 2);
                weights[rarity]--;
                drawn = 1;
            }
        }
        slot++;
    }
}

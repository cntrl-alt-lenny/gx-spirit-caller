#include "game/deck.h"
#include "game/runtime_state.h"
#include "game/save_io.h"

/* Of ten packs 7, 2 and 1 hold the three rarities. With spirit 14 as partner its level moves the
 * shares to 6-3-1, 6-2-2 or 5-3-2. */
static inline void initWeights(int *weights) {
    unsigned int spirit = SAVE_STATE.data.looks;

    weights[0] = 7;
    weights[1] = 2;
    weights[2] = 1;
    spirit = (spirit & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT;
    if (spirit == 14) {
        switch (SAVE_SPLIT_U16(0x9f0, spiritStates[13].level)) {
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

/* Gives each copy in the stock of a pack its rarity: drawn without replacement from each set
 * of ten, seeded with the frame number. Each copy uses two bits in the save. */
void Pack_DrawRarities(int pack) {
    SavedPack *entry;
    int blocks, block, j, drawn, remain;
    int weights[3];
    int rarity, slot;

    if (pack == 0) {
        return;
    }
    Runtime_SetRandomSeed(gSharedState.frame);
    entry = &gSave.packs[pack - 1];
    slot = 0;
    entry->rarities[3] = 0;
    entry->rarities[2] = 0;
    entry->rarities[1] = 0;
    entry->rarities[0] = 0;
    blocks = entry->stock / 10;
    for (block = 0; block < blocks; block++) {
        initWeights(weights);
        for (j = 0; j < 10; j++) {
            drawn = 0;
            while (!drawn) {
                rarity = rand() % 3;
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
    initWeights(weights);
    for (j = 0; j < remain; j++) {
        drawn = 0;
        while (!drawn) {
            rarity = rand() % 3;
            if (weights[rarity] > 0) {
                entry->rarities[slot / 16] |= (rarity + 1) << ((slot % 16) * 2);
                weights[rarity]--;
                drawn = 1;
            }
        }
        slot++;
    }
}

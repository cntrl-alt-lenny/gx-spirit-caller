#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
int Ov002_HasHandCostByCategory(int player, int remaining, int excluded, int kind) {
    u32 i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].handCount) {
    Ov002CardWord *entry;
    Ov002Player *state = &data_ov002_022cf08c.players[player & 1];
    entry = state->hand;
    do {
        int id = entry->id;
        int allowed = id > 0;
        if (excluded == entry->index * 2 + entry->player) allowed = 0;
        switch (kind) {
        case 0: break;
        case 7:
            if (Card_GetType(id) != 0x16) allowed = 0;
            break;
        case 8:
            if (Card_GetType(id) != 0x17) allowed = 0;
            break;
        default:
            if (Card_IsMonster(id) == 0) allowed = 0;
            break;
        }
        if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, entry->index * 2 +
                entry->player) != 0) allowed = 0;
        if (allowed) remaining--;
        i++;
        entry++;
    } while (i < state->handCount);
    }
    return remaining <= 0;
}

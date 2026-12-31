#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_effects.h"

extern unsigned int Card_GetType(int id);
int Ov002_HasSendableHandCost(int player, int remaining, int excluded, int check, int kind) {
    u32 i = 0;
    if (i < gOv002_Duel.players[player & 1].handCount) {
        int id;
        Ov002CardWord *entry;
        Ov002Player *state = &gOv002_Duel.players[player & 1];
        entry = state->hand;
        do {
            id = entry->id;
            int allowed = id > 0;
            if (excluded == entry->index * 2 + entry->player) {
                allowed = 0;
            }
            if (check) {
                if (Card_IsMonster(id) == 0) {
                    allowed = 0;
                }
            }
            if (kind) {
                if (Card_GetType(id) != 0x16) {
                    allowed = 0;
                }
            }
            if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                                         entry->index * 2 + entry->player) != 0) {
                allowed = 0;
            }
            if (Ov002_GoesToGrave(entry->index * 2 + entry->player) == 0) {
                allowed = 0;
            }
            if (allowed) {
                remaining--;
            }
            i++;
            entry++;
        } while (i < state->handCount);
    }
    return remaining <= 0;
}

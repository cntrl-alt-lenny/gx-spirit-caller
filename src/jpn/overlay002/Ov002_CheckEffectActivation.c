#include "game/card_ids.h"
#include "../game/ov002_turn_view.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel_info.h"
#include "game/ov002_areas.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

/* Ov002_CheckEffectActivation: whether the effect of a card can be used now. A card that is still in the hand
 * (zone 11) is put into a free slot for the test and taken back afterwards. */
#include "../game/ov002_duel.h"

extern int Card_GetSpellSpeed(int id);
extern unsigned int Card_GetIcon(int id);
int Ov002_CheckEffectActivation(Ov002Effect *effect, Ov002Effect *other) {
    int result = 0;
    int side = effect->player ^ effect->swapPlayer;
    int cost;
    if (Ov002_IsActivationProhibited(effect)) {
        return 0;
    }
    if (other) {
        int rank = Card_GetSpellSpeed(effect->id);
        if (rank < Card_GetSpellSpeed(other->id)) {
            return 0;
        }
        if (other->id == URIA_LORD_OF_SEARING_FLAMES && !Card_IsMonster(effect->id)) {
            return 0;
        }
    }
    cost = Ov002_GetLifePointCost(effect);
    if (effect->slot == HAND) {
        cost += Ov002_CountActiveCards(CHAIN_ENERGY) * 500;
    }
    if (gOv002_Duel.players[side & 1].lifePoints <= cost) {
        if (side == gOv002_DuelInfo.localPlayer) {
            data_ov002_022d008c.actionBlockReason = 23;
        }
        return 0;
    }
    switch (effect->event) {
    case 31:
    case 32:
    case 33:
        gOv002_Chain.blockSpecialSummon = 1;
        break;
    }
    if (effect->category == 0 && !Card_IsMonster(effect->id) && Card_GetIcon(effect->id) != 2) {
        int player = effect->player;
        u32 zone = effect->slot;
        if (zone == HAND) {
            Ov002CardWord saved;
            int slot = Ov002_FindFreeSpellZone(player);
            int index = Ov002_FindInHand(player, effect->copy);
            saved = gOv002_Duel.players[player & 1].hand[index];
            gOv002_Duel.players[player & 1].slots[slot].active = 1;
            gOv002_Duel.players[player & 1].slots[slot].card = saved;
            gOv002_Duel.players[player & 1].hand[index] =
                *(gOv002_Duel.players[player & 1].hand + gOv002_Duel.players[player & 1].handCount - 1);
            gOv002_Duel.players[player & 1].handCount--;
            effect->slot = slot;
            result = Ov002_CanActivateEffect(effect, other);
            effect->slot = HAND;
            gOv002_Duel.players[player & 1].handCount++;
            gOv002_Duel.players[player & 1].hand[index] = saved;
            Ov002_ClearDuelBytes(&gOv002_Duel.players[player & 1].slots[slot], sizeof(Ov002Slot));
        } else if (zone < FIELD_SLOT) {
            gOv002_Duel.players[player & 1].slots[zone].active = 1;
            result = Ov002_CanActivateEffect(effect, other);
            gOv002_Duel.players[player & 1].slots[effect->slot].active = 0;
        }
    } else {
        result = Ov002_CanActivateEffect(effect, other);
    }
    gOv002_Chain.blockSpecialSummon = 0;
    return result;
}

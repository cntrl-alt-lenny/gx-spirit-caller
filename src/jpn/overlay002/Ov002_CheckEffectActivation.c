#include "game/ov002_areas.h"

/* Ov002_CheckEffectActivation: whether the effect of a card can be used now. A card that is still in the hand
 * (zone 11) is put into a free slot for the test and taken back afterwards. */
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

typedef struct { int pad, side; } Context;
typedef struct { char pad[0xd80]; int message; } State;
typedef struct { char pad[0x5c8]; int flag; } Flags;
extern Context gOv002_DuelInfo;
extern State data_ov002_022d008c;
extern Flags gOv002_Chain;
extern int Ov002_IsActivationProhibited(Ov002Effect *effect);
extern int Card_GetSpellSpeed(int id);
extern int Card_IsMonster(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_GetLifePointCost(Ov002Effect *effect);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_FindInHand(int player, u32 copy);
extern int Ov002_CanActivateEffect(Ov002Effect *effect, Ov002Effect *context);
extern void Ov002_ClearDuelBytes(void *dst, int size);
int Ov002_CheckEffectActivation(Ov002Effect *effect, Ov002Effect *other) {
    int result = 0;
    int side = effect->player ^ effect->swapPlayer;
    int cost;
    if (Ov002_IsActivationProhibited(effect)) return 0;
    if (other) {
        int rank = Card_GetSpellSpeed(effect->id);
        if (rank < Card_GetSpellSpeed(other->id)) return 0;
        if (other->id == 0x19a3 && !Card_IsMonster(effect->id)) return 0;
    }
    cost = Ov002_GetLifePointCost(effect);
    if (effect->slot == HAND) cost += Ov002_CountActiveCards(0x132c) * 500;
    if (gOv002_Duel.players[side & 1].lifePoints <= cost) {
        if (side == gOv002_DuelInfo.side) data_ov002_022d008c.message = 23;
        return 0;
    }
    switch (effect->event) {
    case 31:
    case 32:
    case 33:
        gOv002_Chain.flag = 1;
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
    gOv002_Chain.flag = 0;
    return result;
}

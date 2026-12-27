#include "game/ov002_areas.h"

/* Ov002_CheckEffectActivation: whether the effect of a card can be used now. A card that is still in the hand
 * (zone 11) is put into a free slot for the test and taken back afterwards. */
#include "../game/ov002_duel.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 id; u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1; u16 low:6, index:9, high:1; u16 pad; u32 a, b, c, value; } Card;
typedef struct { int pad, side; } Context;
typedef struct { char pad[0xd80]; int message; } State;
typedef struct { char pad[0x5c8]; int flag; } Flags;
extern Context data_ov002_022cd65c;
extern State data_ov002_022d008c;
extern Flags data_ov002_022ce1a8;
extern int Ov002_IsActivationProhibited(Card *self);
extern int Card_GetSpellSpeed(int id);
extern int Card_IsMonster(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_GetLifePointCost(Card *card);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_FindInHand(u32 a, u32 b);
extern int Ov002_CanActivateEffect(void *effect, void *context);
extern void Ov002_ClearDuelBytes(void *dst, int size);
int Ov002_CheckEffectActivation(Card *self, Card *other) {
    int result = 0;
    int side = self->side ^ self->flip;
    int cost;
    if (Ov002_IsActivationProhibited(self)) return 0;
    if (other) {
        int rank = Card_GetSpellSpeed(self->id);
        if (rank < Card_GetSpellSpeed(other->id)) return 0;
        if (other->id == 0x19a3 && !Card_IsMonster(self->id)) return 0;
    }
    cost = Ov002_GetLifePointCost(self);
    if (self->zone == HAND) cost += Ov002_CountActiveCards(0x132c) * 500;
    if (data_ov002_022cf08c.players[side & 1].lifePoints <= cost) {
        if (side == data_ov002_022cd65c.side) data_ov002_022d008c.message = 23;
        return 0;
    }
    switch (self->tag) {
    case 31:
    case 32:
    case 33:
        data_ov002_022ce1a8.flag = 1;
        break;
    }
    if (self->mode == 0 && !Card_IsMonster(self->id) && Card_GetIcon(self->id) != 2) {
        int player = self->side;
        u32 zone = self->zone;
        if (zone == HAND) {
            Ov002CardWord saved;
            int slot = Ov002_FindFreeSpellZone(player);
            int index = Ov002_FindInHand(player, self->index);
            saved = data_ov002_022cf08c.players[player & 1].hand[index];
            data_ov002_022cf08c.players[player & 1].slots[slot].active = 1;
            data_ov002_022cf08c.players[player & 1].slots[slot].card = saved;
            data_ov002_022cf08c.players[player & 1].hand[index] =
                *(data_ov002_022cf08c.players[player & 1].hand + data_ov002_022cf08c.players[player & 1].handCount - 1);
            data_ov002_022cf08c.players[player & 1].handCount--;
            self->zone = slot;
            result = Ov002_CanActivateEffect(self, other);
            self->zone = HAND;
            data_ov002_022cf08c.players[player & 1].handCount++;
            data_ov002_022cf08c.players[player & 1].hand[index] = saved;
            Ov002_ClearDuelBytes(&data_ov002_022cf08c.players[player & 1].slots[slot], sizeof(Ov002Slot));
        } else if (zone < FIELD_SLOT) {
            data_ov002_022cf08c.players[player & 1].slots[zone].active = 1;
            result = Ov002_CanActivateEffect(self, other);
            data_ov002_022cf08c.players[player & 1].slots[self->zone].active = 0;
        }
    } else {
        result = Ov002_CanActivateEffect(self, other);
    }
    data_ov002_022ce1a8.flag = 0;
    return result;
}

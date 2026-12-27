#include "game/ov002_areas.h"

/* Ov002_CanActivateLifeAbsorbingMachine: Ov002_SlotHasCurrentTurnEffect for the card's own player, kind 11 and card 0x14c0. */
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 rest : 15;
} Card;

extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);

int Ov002_CanActivateLifeAbsorbingMachine(Card *self) {
    return Ov002_SlotHasCurrentTurnEffect(self->player, PLAYER_EFFECTS, 0x14c0);
}

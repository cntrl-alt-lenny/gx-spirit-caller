#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v);

int Ov002_EndPhaseGodCards(int turnPlayer) {
    int side;
    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        Ov002Player *base = &DUEL.players[player & 1];
        int slot;

        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            int id = Ov002_GetSlotCardId(player, slot);
            unsigned flags = base->slots[slot].flags;
            if ((flags >> 4) & 1) {
                unsigned faceUp = base->slots[slot].faceUp;
                faceUp &= ~((flags >> 6) & 1);
                unsigned enabled = ~(((flags >> 1) | (flags >> 2)) & 1);
                if (!(faceUp & enabled)) {
                    continue;
                }
                if (id != OBELISK_THE_TORMENTOR && id != SLIFER_THE_SKY_DRAGON &&
                        id != THE_WINGED_DRAGON_OF_RA) {
                    continue;
                }
                {
                    Ov002CardWord *word = &base->slots[slot].card;
                    Ov002_QueueCardActivation(player, slot, COPY_AT(word));
                    Ov002_SendSlotToGraveByCardId(player, slot, 0, 0);
                    return 0;
                }
            }
        }
    }
    return 1;
}

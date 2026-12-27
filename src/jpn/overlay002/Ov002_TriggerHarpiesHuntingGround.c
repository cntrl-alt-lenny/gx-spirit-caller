#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueSetSlotCounter(int player, int slot, int value);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

int Ov002_TriggerHarpiesHuntingGround(void) {
    int player, pass, side, shift;
    char *row;
    unsigned int flags;

    for (player = 0; player < 2; player++) {
        if (Ov002_GetSlotCardId(player, FIELD_SLOT) == HARPIES_HUNTING_GROUND) {
            row = ROW_BYTES(player);
            if (((Ov002Player *)row)->slots[FIELD_SLOT].faceUp != 0) {
                flags = ((Ov002Player *)row)->slots[FIELD_SLOT].flags;
                if (!(((flags >> 1) | (flags >> 2)) & 1) &&
                        ((Ov002Player *)row)->slots[FIELD_SLOT].counter != 0) {
                    for (pass = 0; pass < 2; pass++) {
                        flags = ((Ov002Player *)row)->slots[FIELD_SLOT].counter;
                        side = TURN.turnPlayer ^ pass;
                        shift = side * 16;
                        if ((0xffff << shift) & flags) {
                            Ov002CardWord *card = &((Ov002Player *)row)->slots[FIELD_SLOT].card;
                            Ov002_TryTriggerEffect(((player << 31) & 0x80000000) |
                                                           (((player != side) << 24) & 0x1000000) |
                                                           (0x2a0000 | HARPIES_HUNTING_GROUND),
                                    (unsigned short)(COPY_AT(card)), 0);
                        }
                    }
                    Ov002_QueueSetSlotCounter(player, FIELD_SLOT, 0);
                    return 1;
                }
            }
        }
    }
    return 0;
}

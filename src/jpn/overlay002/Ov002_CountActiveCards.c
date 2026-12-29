#include "../game/ov002_effects.h"
#include "../game/ov002_turn.h"
#include "../game/card_text.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

extern u32 Card_GetIcon(int id);

/* Count the active copies of a card on both sides, without those that are leaving the field.
 * The card decides which slots are searched: monster slots, back row or field slot. */
int Ov002_CountActiveCards(int id) {
    int slot;
    int player;
    int count = 0;

    if (Card_IsMonster(id)) {
        int firstBit;

        for (player = 0, firstBit = 0; player < 2; player++, firstBit += 16) {
            char *row = ROW_BYTES(player);

            for (slot = 0; slot < MONSTER_SLOTS; slot++, row += sizeof(Ov002Slot)) {
                if (id == Ov002_GetSlotCardId(player, slot)) {
                    u32 flags = CURSOR_SLOT(row).flags;
                    u16 faceUp = CURSOR_SLOT(row).faceUp;

                    if (EFFECT_ACTIVE(faceUp, flags)) {
                        if ((TURN.leavingSlots & (1 << (slot + firstBit))) == 0) {
                            count++;
                        }
                    }
                }
            }
        }
    } else if (Card_GetIcon(id) != 2) { /* 2: a Field Spell */
        int firstBit;

        for (player = 0, firstBit = 0; player < 2; player++, firstBit += 16) {
            char *row = ROW_BYTES(player) + FIRST_BACK_ROW * sizeof(Ov002Slot);

            for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++, row += sizeof(Ov002Slot)) {
                if (id == Ov002_GetSlotCardId(player, slot)) {
                    u32 flags = CURSOR_SLOT(row).flags;
                    u16 faceUp = CURSOR_SLOT(row).faceUp;

                    if (EFFECT_ACTIVE(faceUp, flags)) {
                        if ((TURN.leavingSlots & (1 << (slot + firstBit))) == 0) {
                            count++;
                        }
                    }
                }
            }
        }
    } else {
        for (player = 0; player < 2; player++) {
            if (id == Ov002_GetSlotCardId(player, FIELD_SLOT)) {
                u32 flags = SLOT(player, FIELD_SLOT).flags;
                u16 faceUp = SLOT(player, FIELD_SLOT).faceUp;

                if (EFFECT_ACTIVE(faceUp, flags)) {
                    if ((TURN.leavingSlots & (1 << (FIELD_SLOT + player * 16))) == 0) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}

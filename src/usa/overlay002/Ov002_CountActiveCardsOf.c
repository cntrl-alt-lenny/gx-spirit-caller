#include "../game/ov002_effects.h"
#include "../game/ov002_turn.h"
#include "../game/card_text.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

extern unsigned int Card_GetIcon(int id);
extern char gOv002_Duel_FieldZoneFaceUp[];
extern char gOv002_Duel_FieldZoneFlags[];     /* flags of the first player's Field Spell Zone */

/* Counts the player's face-up, not negated cards of an id in the zones where it belongs. Cards
 * leaving the field do not count, nor does the slot `except`, which is not tested for a Field
 * Spell. */
int Ov002_CountActiveCardsOf(int player, int id, int except) {
    int i;
    int count = 0;
    if (Card_IsMonster(id)) {
        char *row = ROW_BYTES(player);
        for (i = 0; i <= LAST_MONSTER_SLOT; row += sizeof(Ov002Slot), i++) {
            if (Ov002_GetSlotCardId(player, i) == id && i != except) {
                u32 flags = CURSOR_SLOT(row).flags;
                if (EFFECT_ACTIVE(CURSOR_SLOT(row).faceUp, flags) &&
                    !(TURN.leavingSlots & (1 << ((player << 4) + i))))
                    count++;
            }
        }
    } else if (Card_GetIcon(id) != 2) { /* icon 2: Field Spell */
        char *row = ROW_BYTES(player) + FIRST_BACK_ROW * sizeof(Ov002Slot);
        for (i = FIRST_BACK_ROW; i < FIELD_SLOT; row += sizeof(Ov002Slot), i++) {
            if (Ov002_GetSlotCardId(player, i) == id && i != except) {
                u32 flags = CURSOR_SLOT(row).flags;
                if (EFFECT_ACTIVE(CURSOR_SLOT(row).faceUp, flags) &&
                    !(TURN.leavingSlots & (1 << ((player << 4) + i))))
                    count++;
            }
        }
    } else {
        if (Ov002_GetSlotCardId(player, FIELD_SLOT) == id) {
            int row = PLAYER_OFFSET(player);
            /* Keep the byte offset for flags and faceUp to match the indexed load. */
            u32 flags = *(u32 *)(gOv002_Duel_FieldZoneFlags + row);
            if (EFFECT_ACTIVE(*(u16 *)(gOv002_Duel_FieldZoneFaceUp + row), flags) &&
                !(TURN.leavingSlots & (1 << ((player << 4) + FIELD_SLOT))))
                count++;
        }
    }
    return count;
}

#include "../game/ov002_effect_rows.h"
#include "../game/ov002_card_word.h"

typedef struct {
    char pad[FIRST_SLOT_OFFSET];
    Ov002CardWord card;
} SlotCursor;

extern unsigned int Card_GetType(int id);

int Ov002_FitsSlotMaskOfDispel(Ov002Effect *effect, int player, int slot) {
    int row, col, id;
    unsigned int cursor;

    if (slot < MONSTER_SLOTS || slot > 10) {
        return 0;
    }
    player &= 1;
    player *= PLAYER_BYTES;
    row = player;
    slot *= SLOT_BYTES;
    col = slot;
    cursor = (unsigned int)(gOv002_Duel + row);
    cursor += col;
    id = ((SlotCursor *)cursor)->card.id;
    if (id == 0) {
        return 0;
    }
    /* The byte view uses the faceUp label separately from the card word. */
    if (*(u16 *)(gOv002_Duel_SlotActive + row + col) == 0) {
        return 0;
    }
    if (Card_GetType(id) == 23) {
        return 0;
    }

    return effect->copy !=
            ((Ov002CardWord *)(gOv002_Duel + row + FIRST_SLOT_OFFSET + col))->index * 2 +
            ((Ov002CardWord *)(gOv002_Duel + row + FIRST_SLOT_OFFSET + col))->player;
}


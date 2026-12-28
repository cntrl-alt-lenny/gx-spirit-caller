#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"

extern int Ov002_CountActiveMonstersOfIncludingBattle(int player, int id);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

int Ov002_DestroyBackRowWithout173C(void) {
    int player, slot, pass;

    for (pass = 0; pass < 2; pass++) {
        Ov002Slot *card;
        char *cursor, *base;
        player = TURN.turnPlayer ^ pass;
        base = ROW_BYTES(player);
        card = (Ov002Slot *)(base + 0x94);
        cursor = base + SLOT_OFFSET(FIRST_BACK_ROW);
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT;
                slot++, card++, cursor += sizeof(Ov002Slot)) {
            if (card->card.id == 0x1760 || card->card.id == 0x1765) {
                u32 flags = CURSOR_SLOT(cursor).flags;
                u16 active = CURSOR_SLOT(cursor).faceUp;
                if ((active & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1)) != 0) {
                    if (Ov002_CountActiveMonstersOfIncludingBattle(player, 0x173c) == 0) {
                        Ov002_DestroySlotByCardId(player, slot, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

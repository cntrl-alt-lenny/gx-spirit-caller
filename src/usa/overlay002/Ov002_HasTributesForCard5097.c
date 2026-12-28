#include "../game/ov002_summon.h"

enum { GRAND_TIKI_ELDER = 0x13e5, MELCHID_THE_FOUR_FACE_BEAST = 0x13e7 };

extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_HasTributesForCard5097(int player) {
    int side;
    int slot;
    int i;

    if (Ov002_CountTributableMonstersExcept(player, -1) < 2) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_CanTribute(player, side, slot) != 0) {
                switch (Ov002_GetSlotCardId(side, slot)) {
                case GRAND_TIKI_ELDER:
                case MELCHID_THE_FOUR_FACE_BEAST:
                    return 1;
                }
            }
        }
    }
    return 0;
}

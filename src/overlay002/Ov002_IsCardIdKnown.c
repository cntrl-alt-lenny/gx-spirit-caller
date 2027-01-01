#include "game/ov002_duel.h"
#include "game/ov002_card_info.h"

/* Whether the local player has seen any copy of this card in the duel. Record 0 is not used. */
int Ov002_IsCardIdKnown(int id) {
    int i;
    Ov002CardRecord *record = &gOv002_Duel.records[1];
    for (i = 1; i < 0x100; i++, record++) {
        if (record->id == id) {
            if (record->known) {
                return 1;
            }
        }
    }
    return 0;
}

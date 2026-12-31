/* Ov002_IsCardIdKnown: search records[1..0xff] for id==arg0; if found and
 * known is set, return TRUE. */
#include "../game/ov002_duel.h"
#include "../game/ov002_card_info.h"

int Ov002_IsCardIdKnown(int id) {
    int i;
    Ov002CardRecord *e = &gOv002_Duel.records[1];
    for (i = 1; i < 0x100; i++, e++) {
        if (e->id == id) {
            if (e->known) {
                return 1;
            }
        }
    }
    return 0;
}

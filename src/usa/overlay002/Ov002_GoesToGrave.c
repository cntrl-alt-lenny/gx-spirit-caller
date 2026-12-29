#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_leave_field.h"

int Ov002_GoesToGrave(int copy) {
    int flags = Ov002_GetRemoveInsteadMask();

    if (flags & 1) {
        return 0;
    }
    if (flags & 2) {
        Ov002CardRecord *record = &gOv002_Duel.records[copy];
        int id = record->id;
        if (Card_IsMonster(id) != 0) {
            return 0;
        }
    }
    if (flags & 4) {
        if ((copy & 1) == 0) {
            return 0;
        }
    }
    if (flags & 8) {
        if ((copy & 1) == 1) {
            return 0;
        }
    }
    return 1;
}

#include "../game/ov002_duel.h"

extern int Ov002_GetRemoveInsteadMask(void);
extern int Card_IsMonster(int id);

int Ov002_GoesToGrave(int arg0) {
    int flags = Ov002_GetRemoveInsteadMask();

    if (flags & 1) {
        return 0;
    }
    if (flags & 2) {
        Ov002CardRecord *p = &data_ov002_022cf08c.records[arg0];
        int id = p->id;
        if (Card_IsMonster(id) != 0) {
            return 0;
        }
    }
    if (flags & 4) {
        if ((arg0 & 1) == 0) {
            return 0;
        }
    }
    if (flags & 8) {
        if ((arg0 & 1) == 1) {
            return 0;
        }
    }
    return 1;
}

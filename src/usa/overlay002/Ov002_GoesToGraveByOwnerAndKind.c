#include "../game/ov002_leave_field.h"

int Ov002_GoesToGraveByOwnerAndKind(int owner, int kind) {
    int flags = Ov002_GetRemoveInsteadMask();
    if (flags & 1) {
        return 0;
    }
    if ((flags & 2) && kind != 0) {
        return 0;
    }
    if (flags & 4) {
        if (owner == 0) {
            return 0;
        }
    }
    if (flags & 8) {
        if (owner == 1) {
            return 0;
        }
    }
    return 1;
}

#include "../game/ov016_core.h"

void Ov016_SwapFriends(Friend *a, Friend *b) {
    Friend swap;

    MI_CpuCopyBytes(b, &swap, sizeof(Friend));
    MI_CpuCopyBytes(a, b, sizeof(Friend));
    MI_CpuCopyBytes(&swap, a, sizeof(Friend));
}

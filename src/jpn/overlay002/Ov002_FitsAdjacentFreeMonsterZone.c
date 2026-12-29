#include "../game/ov002_effect.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_slot_stats.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

s32 Ov002_FitsAdjacentFreeMonsterZone(Ov002Effect *obj, s32 a, s32 b) {
    s32 v;
    if (b > 4) {
        return 0;
    }
    v = obj->slot;
    if (b == v - 1 || b == v + 1) {
        if (Ov002_IsZoneFreeIncludingBattle(a, b) == 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

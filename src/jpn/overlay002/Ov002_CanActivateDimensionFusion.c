#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

struct Ov002Effect;
int Ov002_CanActivateDimensionFusion(struct Ov002Effect *a) {
    int i;
    for (i = 0; i < 2; i++) {
        if (Ov002_CountFreeMonsterZonesFor(a, i) == 0) {
            continue;
        }
        if (Ov002_CanSpecialSummon(i) == 0) {
            continue;
        }
        if (Ov002_CountListableCards(i, *(unsigned short *)a, 0) != 0) {
            return 1;
        }
    }
    return 0;
}

#include "../game/ov006_core.h"

u16 Ov006_GetShownCount(CardStore *store, int list, int copies) {
    if (copies) {
        return store->copyCounts[list];
    }
    return store->shownCounts[list];
}

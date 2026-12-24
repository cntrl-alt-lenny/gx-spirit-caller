#include "../game/ov006_core.h"

u16 Ov006_GetRelatedCard(CardStore *store, int index) {
    if (index >= store->relatedCount) {
        return 0;
    }
    return store->related[index];
}

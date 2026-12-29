#include "../game/ov006_core.h"

int Ov006_AllocRelatedCards(CardStore *store) {
    Card_LoadLinks();
    if (store->related == 0) {
        store->related = Memory_AllocForGroup(TRUNK_SIZE * sizeof(u16), 16, 0);
    }
    return 1;
}

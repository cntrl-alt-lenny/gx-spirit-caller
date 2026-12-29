#include "../game/ov006_core.h"

int Ov006_FreeRelatedCards(CardStore *store) {
    u16 *related = store->related;

    if (related != 0) {
        Memory_FreeBlock(related);
        store->related = 0;
    }
    return 1;
}

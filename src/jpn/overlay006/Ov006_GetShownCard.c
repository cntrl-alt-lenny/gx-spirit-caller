#include "../game/ov006_core.h"

u16 Ov006_GetShownCard(CardStore *store, int list, int index, int copies) {
    return GetShownList(store, list, copies)[index].id;
}

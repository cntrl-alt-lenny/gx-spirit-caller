#include "../game/ov006_core.h"

int Ov006_GetShownAmount(CardStore *store, int list, int index, int copies) {
    return GetShownList(store, list, copies)[index].amount;
}

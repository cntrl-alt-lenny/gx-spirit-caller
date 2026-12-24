#include "../game/ov006_core.h"

int Ov006_FreeReadings(CardStore *store) {
    if (store->readingIndex != 0) {
        Task_Invoke(store->readingIndex);
        store->readingIndex = 0;
    }
    if (store->readings != 0) {
        Task_Invoke(store->readings);
        store->readings = 0;
    }
    return 1;
}

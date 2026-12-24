#include "../game/ov006_core.h"

extern const char gOv006_PathReadingIndex[], gOv006_PathReadings[];

/* How the Japanese names are read, for the order of the kana. */
int Ov006_LoadReadings(CardStore *store) {
    if (store->readingIndex == 0) {
        store->readingIndex = File_Load(gOv006_PathReadingIndex, 4, 0);
    }
    if (store->readings == 0) {
        store->readings = File_Load(gOv006_PathReadings, 4, 0);
    }
    return 1;
}

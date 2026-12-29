#include "../game/ov002_slot_stats.h"

int Ov002_GetLowestActiveSerial(int cardId) {
    int first = Ov002_GetLowestActiveSerialOf(0, cardId);
    int second = Ov002_GetLowestActiveSerialOf(1, cardId);
    if (first == 0) {
        return second;
    }
    if (second == 0) {
        return first;
    }
    if (first >= second) {
        first = second;
    }
    return first;
}

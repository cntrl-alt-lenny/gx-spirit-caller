#include "../game/ov006_core.h"

int Ov006_CompareCardIds(const void *a, const void *b) {
    return *(const u16 *)a - *(const u16 *)b;
}

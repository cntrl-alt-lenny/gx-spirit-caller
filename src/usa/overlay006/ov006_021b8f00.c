#include "../game/ov006_core.h"

/* By card number. */
int Ov006_CompareEntries(const void *a, const void *b) {
    return ((const CardEntry *)a)->id - ((const CardEntry *)b)->id;
}

#include "../game/buddy_service.h"

int Gpi_HashProfileId(void *item, int size) {
    int *key = item;

    return *key % size;
}

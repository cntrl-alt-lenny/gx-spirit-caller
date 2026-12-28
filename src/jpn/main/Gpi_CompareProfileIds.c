#include "../game/buddy_service.h"

int Gpi_CompareProfileIds(void *left, void *right) {
    int *a = left;
    int *b = right;

    return *a - *b;
}

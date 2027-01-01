/* Debug messages lead nowhere in the finished game. */
#include "game/buddy_service.h"

void Gpi_IgnoreDebugMessage(int a, ...) {
    (void)a;
}

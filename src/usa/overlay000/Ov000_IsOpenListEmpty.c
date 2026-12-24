#include "../game/ov000_route.h"

int Ov000_IsOpenListEmpty(const RouteOpenList *open) {
    return open->count == 0;
}

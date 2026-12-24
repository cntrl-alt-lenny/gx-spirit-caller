/* Takes the best node from the end of the open list. */
#include "../game/ov000_route.h"

int Ov000_PopOpenNode(void *unused, RouteOpenList *open) {
    int *node;

    if (open->count == 0) {
        node = 0;
    } else {
        node = &open->nodes[--open->count];
    }
    return *node;
}

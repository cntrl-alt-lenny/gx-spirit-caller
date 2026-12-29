#include "../game/ov000_route.h"

void Ov000_FreeSearch(RouteSearch *search) {
    if (search->nodes.nodes != 0) {
        Memory_FreeBlock(search->nodes.nodes);
        search->nodes.nodes = 0;
    }
    if (search->open.nodes != 0) {
        Memory_FreeBlock(search->open.nodes);
        search->open.nodes = 0;
    }
    search->isStarted = 0;
}

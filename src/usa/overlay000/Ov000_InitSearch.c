/* Empty lists: 64 open nodes, 512 nodes. */
#include <nitro/mi.h>

#include "../game/ov000_route.h"

void Ov000_InitSearch(RouteSearch *search) {
    if (search->open.nodes != 0) {
        Memory_FreeBlock(search->open.nodes);
        search->open.nodes = 0;
    }
    search->open.nodes = Memory_AllocForGroup(64 * sizeof(int), 4, 0);
    search->open.capacity = 64;
    search->open.count = 0;
    if (search->open.nodes != 0) {
        Fill32(0, search->open.nodes, search->open.capacity * sizeof(int));
        search->open.count = 0;
    }
    if (search->nodes.nodes != 0) {
        Memory_FreeBlock(search->nodes.nodes);
        search->nodes.nodes = 0;
    }
    search->nodes.nodes = Memory_AllocForGroup(512 * sizeof(RouteNode), 4, 0);
    search->nodes.capacity = 512;
    search->nodes.count = 0;
    if (search->nodes.nodes != 0) {
        Fill32(0, search->nodes.nodes, search->nodes.capacity * sizeof(RouteNode));
        search->nodes.count = 0;
    }
    search->isStarted = 1;
}

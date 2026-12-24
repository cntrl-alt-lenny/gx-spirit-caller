#include "../game/ov000_route.h"

RouteNode *Ov000_GetParentNode(RouteNodes *nodes, int node) {
    RouteNode *allNodes = nodes->nodes;
    return &allNodes[allNodes[node].state.parent];
}

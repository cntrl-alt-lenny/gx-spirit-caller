#include "../game/ov000_route.h"

int Ov000_IsGoal(void *unused, const RouteTile *tile, RoutePosition goal) {
    /* The union only makes the compiler copy the tile as two halfwords and keep both copies. Plain
     * copies, whole or by member, directly or in a helper, give other bytes. */
    union {
        RouteTile tile;
        u16 halves[2];
    } copy, converted;
    RouteTile goalTile;

    Ov011_GetTile(&converted.tile, goal);
    copy.halves[0] = converted.halves[0];
    copy.halves[1] = converted.halves[1];
    goalTile = copy.tile;
    return tile->x == goalTile.x && tile->y == goalTile.y;
}

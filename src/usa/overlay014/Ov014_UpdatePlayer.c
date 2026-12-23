#include "../game/ov014_core.h"

/* Loads new hair or a new face, with the sprites hidden; otherwise shows them. */
int Ov014_UpdatePlayer(CharaMakePlayer *player) {
    if (player->changed != 0) {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~PLANE_OBJ);
        if (player->changed & CHANGED_HAIR) {
            Ov014_LoadHair(player);
        }
        if (player->changed & CHANGED_FACE) {
            Ov014_LoadFace(player);
        }
        return 1;
    } else {
        u32 planes = (REG_DISPCNT & PLANES_MASK) >> 8;

        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes | PLANE_OBJ);
        return 1;
    }
}

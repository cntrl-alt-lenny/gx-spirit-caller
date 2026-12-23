#include "../game/ov014_core.h"

/* The four parts of the character as Save.looks has them. */
u32 Ov014_GetLooks(CharaMakePlayer *player) {
    u32 hair = player->hair;
    u32 face = player->face;
    u32 clothes = player->clothes;
    u32 disk = player->disk;
    u32 looks = 0;

    looks |= hair & 31;
    looks |= (face & 31) << LOOKS_FACE_SHIFT;
    looks |= (clothes & 31) << LOOKS_CLOTHES_SHIFT;
    looks |= (disk & 31) << LOOKS_DISK_SHIFT;
    return looks;
}

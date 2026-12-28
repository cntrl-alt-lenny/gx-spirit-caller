#include "../game/ov016_core.h"

/* Loads another friend, or moves the figure and the spirit in or, at the end, out. */
int Ov016_UpdateFriendInfo(FriendInfo *info) {
    Friend *friend = &gOv016_Friends[info->friend];

    if (info->leaving == 0) {
        if (info->changed == 0) {
            if (info->x < FIGURE_X) {
                info->x += 16;
            }
            if (info->spiritX < SPIRIT_X) {
                info->spiritX += 16;
            }
        } else if (info->x < 0) {
            Ov016_LoadFriendPictures(info, friend);
            Ov016_DrawFriendInfo(info, friend);
            info->changed = 0;
        }
    } else {
        if (info->x > -160) {
            info->x -= 24;
        }
        if (info->spiritX > -216) {
            info->spiritX -= 24;
        }
    }
    return 1;
}

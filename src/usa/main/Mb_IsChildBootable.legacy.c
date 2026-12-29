#include "../game/download_images.h"
#include "../game/download_play.h"

int Mb_IsChildBootable(unsigned int child) {
    if (gMbWork && Mb_IsValidChildId(child)) {
        if (gMbWork->childStates[child - 1] == MB_CHILD_DOWNLOADED) {
            return 1;
        }
    }
    return 0;
}

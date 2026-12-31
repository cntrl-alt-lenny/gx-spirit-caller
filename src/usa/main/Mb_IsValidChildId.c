#include "../game/download_play.h"

int Mb_IsValidChildId(unsigned int x) {
    if (x >= 1 && x <= 0xf) {
        return 1;
    }
    return 0;
}

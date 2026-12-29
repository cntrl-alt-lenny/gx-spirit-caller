/* Count 16-bit units up to the first zero. */

#include "../game/download_images.h"

int Mb_CountTextUnits(const unsigned short *s) {
    unsigned short c = *s++;
    int n = 0;
    if (c != 0) {
        do {
            c = *s++;
            n++;
        } while (c != 0);
    }
    return n;
}

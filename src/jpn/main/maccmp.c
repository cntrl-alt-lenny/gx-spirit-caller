#include "../game/network_packets.h"

int maccmp(const unsigned short *left, const unsigned short *right) {
    int i;

    for (i = 0; i < 3; i++) {
        if (*left++ != *right++) {
            return 1;
        }
    }
    return 0;
}

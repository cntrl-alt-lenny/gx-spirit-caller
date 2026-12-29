#include "../game/sound_commands.h"

extern const unsigned char gSndTenthDbVolumeTable[];

unsigned short SND_CalcChannelVolume(int v) {
    int level;
    unsigned int base;
    if (v < -723) {
        v = -723;
    } else if (v > 0) {
        v = 0;
    }
    base = gSndTenthDbVolumeTable[v + 723];
    if (v < -240) {
        level = 3;
    } else if (v < -120) {
        level = 2;
    } else if (v < -60) {
        level = 1;
    } else {
        level = 0;
    }
    return base | (level << 8);
}

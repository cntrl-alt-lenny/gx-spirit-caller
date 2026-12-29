/* Reduce the amplitude to zero, reversing the sign every two steps. */
#include "../game/script_layers.h"

int Script_ComputeDampedShake(int elapsed, int duration, int unused, int *target, int *out) {
    int remaining = duration - elapsed;
    out[0] = target[0] * remaining / duration;
    out[1] = target[1] * remaining / duration;
    out[2] = target[2] * remaining / duration;
    if (remaining & 2) {
        out[0] = -out[0];
        out[1] = -out[1];
        out[2] = -out[2];
    }
    return 1;
}

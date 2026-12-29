#include "../game/clock_read.h"

int RTCi_ConvertTimeToSecond(int *t) {
    return (t[0] * 60 + t[1]) * 60 + t[2];
}

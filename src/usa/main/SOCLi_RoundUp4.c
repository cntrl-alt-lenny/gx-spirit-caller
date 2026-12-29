#include "../game/sockets.h"

int SOCLi_RoundUp4(int x) {
    return (x + 3) & ~3;
}

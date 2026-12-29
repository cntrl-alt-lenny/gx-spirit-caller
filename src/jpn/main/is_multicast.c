#include "../game/cps.h"

int is_multicast(unsigned int address) {
    return (address & 0xf0000000u) == 0xe0000000u;
}

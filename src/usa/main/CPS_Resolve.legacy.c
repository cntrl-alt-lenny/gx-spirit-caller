#include "../game/sockets.h"

#define NAME_SERVER_COUNT 2

extern int rawip(char *str, unsigned int *out); /* reads "a.b.c.d"; 0 when it is something else */

static inline unsigned int next_random(void) {
    gCpsRandom.state = gCpsRandom.multiplier * gCpsRandom.state + gCpsRandom.increment;
    return gCpsRandom.state >> 32;
}

/* Turns a host name or a written address into an address. Asks both name servers in turn, up to
 * three times; one that says the name does not exist is not asked again. Returns 0 when it is not
 * found. */
unsigned int CPS_Resolve(char *name) {
    unsigned int address;
    unsigned short id[NAME_SERVER_COUNT];
    unsigned char active[NAME_SERVER_COUNT];
    int i = 0, j;

    id[0] = ((u64)next_random() * 0x10000) >> 32;
    id[1] = ((u64)next_random() * 0x10000) >> 32;
    if (rawip(name, &address)) {
        return address;
    }
    active[0] = 1;
    active[1] = 1;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < NAME_SERVER_COUNT; j++) {
            if (active[j]) {
                address = resolve_sub(name, gDnsServers[j], id[j]);
                if (address != 0 && address != -1) {
                    goto addressFound;
                }
                if (address == -1) {
                    active[j] = 0;
                }
            }
        }
    }
addressFound:
    if (address == -1) {
        address = 0;
    }
    return address;
}

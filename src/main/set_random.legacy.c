#include "game/cps_random.h"
#include "game/cps_data.h"
#include "game/network_packets.h"
#include "game/secure_session.h"
#include <nitro/cps_hash.h>
#include <nitro/os_irq.h>

#include "game/cps.h"
#include "game/cps_threads.h"

/* Fills `dst` with `len` random bytes, none of them 0. They are SHA-1 digests of a seed of 20 bytes;
 * after each digest, seed = seed + digest + 1. */
void set_random(unsigned char *dst, int len) {
    CpsSha1 ctx;
    unsigned char bytes[20];
    unsigned int value;
    int irq, i, pos, j;
    unsigned int carry, sum;
    unsigned int byte;
    unsigned char *q;
    unsigned char *p;

    if (gCpsSslRandomSeeded == 0) {
        gCpsRandom.state = gCpsRandom.multiplier * gCpsRandom.state + gCpsRandom.increment;
        value = gCpsRandom.state >> 32;
        CPS_SslAddRandomSeed(&value, 4);
    }
    for (i = 0, pos = 20; i < len;) {
        if (pos == 20) {
            CPSi_sha1_init(&ctx);
            irq = OS_DisableIrq();
            CPSi_sha1_calc(&ctx, gCpsSslRandomSeed, 20);
            CPSi_sha1_result_prng(&ctx, bytes);
            carry = 1;
            p = gCpsSslRandomSeed + 19;
            j = 19;
            q = bytes + 19;
            for (; j >= 0; j--) {
                sum = *p + *q-- + carry;
                *p = sum;
                carry = sum >> 8;
                p--;
            }
            value = sum;
            OS_RestoreIrq(irq);
            pos = 0;
        }
        byte = bytes[pos++];
        if (byte != 0) {
            dst[i++] = byte;
        }
    }
}

/* The MD5 part of the "finished" message: hashes the sender's label, the first 0x30 bytes of a and 0x30
 * bytes of 0x36, starts again and hashes the same 0x30 bytes of a, 0x30 bytes of 0x5c and the first hash.
 * The result goes to b. The running hash lives at 0x3a4 of a. */

#include <nitro/cps_hash.h>
#include <nitro/mi.h>

extern char gSslServerFinishedLabel[];
extern char gSslClientSenderTag[];

void finished_md5(char *a, char *b, int c) {
    char *sub = a + 0x3a4;
    char localBuf[0x30];

    if (((unsigned char)a[0x454] ^ c) != 0) {
        CPSi_md5_calc(sub, gSslServerFinishedLabel, 4);
    } else {
        CPSi_md5_calc(sub, gSslClientSenderTag, 4);
    }

    CPSi_md5_calc(sub, a, 0x30);
    MI_CpuFill8(localBuf, 0x36, 0x30);
    CPSi_md5_calc(sub, localBuf, 0x30);
    CPSi_md5_result(sub, b);
    CPSi_md5_init((unsigned int *)sub);

    CPSi_md5_calc(sub, a, 0x30);
    MI_CpuFill8(localBuf, 0x5c, 0x30);
    CPSi_md5_calc(sub, localBuf, 0x30);
    CPSi_md5_calc(sub, b, 0x10);
    CPSi_md5_result(sub, b);
}

/* The second hash includes the first hash, which it then replaces in b. */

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

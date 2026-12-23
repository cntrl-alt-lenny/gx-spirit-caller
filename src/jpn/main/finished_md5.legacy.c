/* finished_md5: pick a 4-byte tag (data_02101e38 vs data_02101e40)
 * based on a[0x454]==c, splice it + a's own leading 0x30 bytes + a
 * zero-filled staging buffer into a+0x3a4, hand off to CPSi_md5_result,
 * finalize via CPSi_md5_init, then repeat the splice with a different
 * fill byte plus b's own bytes before a second CPSi_md5_result call.
 */

#include <nitro/cps_hash.h>
#include <nitro/mi.h>

extern char data_02101e38[];
extern char data_02101e40[];

void finished_md5(char *a, char *b, int c) {
    char *sub = a + 0x3a4;
    char localBuf[0x30];

    if (((unsigned char)a[0x454] ^ c) != 0) {
        CPSi_md5_calc(sub, data_02101e38, 4);
    } else {
        CPSi_md5_calc(sub, data_02101e40, 4);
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

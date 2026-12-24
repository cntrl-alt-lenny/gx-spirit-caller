/* CPS_TcpClose: poll a global callback + a target's flag with a
 * ~39-tick timeout, driven off OS_GetTick()'s 64-bit counter shifted
 * right 16 (mid-precision timer extraction: `(u32)(t >> 16)`, which
 * lowers to the register-pair idiom `(lo>>16)|(hi<<16)`).
 */

#include <nitro/os_time.h>

struct Target02070bac {
    unsigned char pad_00[0x8];
    unsigned char field_8; /* 0x8 */
    unsigned char field_9;   /* 0x9 */
};

struct Inner02070bac {
    unsigned char pad_00[0xa4];
    struct Target02070bac *field_a4; /* 0xa4 */
};

struct S021a63d0 {
    unsigned char pad_00[0x4];
    struct Inner02070bac *field_4; /* 0x4 */
};

extern struct S021a63d0 gOsThreadInfo;
extern int (*data_0219ef14)(void);
extern void CPSi_SslClose(struct Target02070bac *arg);
extern void func_0207445c(void);

void CPS_TcpClose(void) {
    struct Target02070bac *t = gOsThreadInfo.field_4->field_a4;
    unsigned int t0;

    if (t == 0) {
        return;
    }

    if (t->field_9 != 0) {
        CPSi_SslClose(t);
    }

    t0 = (unsigned int)(OS_GetTick() >> 16);

    while (data_0219ef14() != 0 && t->field_8 != 0 &&
           (int)((unsigned int)(OS_GetTick() >> 16) - t0) < 0x27) {
        func_0207445c();
    }

    t->field_8 = 0;
}

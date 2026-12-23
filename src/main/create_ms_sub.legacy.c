#include <nitro/cps_hash.h>

extern int  func_020aaddc(const char *s);

void create_ms_sub(void *a0, char *a1, char *a2) {
    char local[0x14];
    void *p;

    p = a2 + 0x348;
    CPSi_sha1_init(p);
    CPSi_sha1_calc(p, a1, func_020aaddc(a1));
    CPSi_sha1_calc(p, a2, 0x30);
    CPSi_sha1_calc(p, a2 + 0x34, 0x40);
    CPSi_sha1_result(p, local);

    p = a2 + 0x3fc;
    CPSi_md5_init(p);
    CPSi_md5_calc(p, a2, 0x30);
    CPSi_md5_calc(p, local, 0x14);
    CPSi_md5_result(p, a0);
}

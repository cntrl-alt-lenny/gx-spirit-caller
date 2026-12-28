#include <nitro/cps_hash.h>

extern int  Runtime_GetStringLength(const char *s);

void create_ms_sub(void *output, char *a1, char *context) {
    char local[0x14];
    void *p;

    p = context + 0x348;
    CPSi_sha1_init(p);
    CPSi_sha1_calc(p, a1, Runtime_GetStringLength(a1));
    CPSi_sha1_calc(p, context, 0x30);
    CPSi_sha1_calc(p, context + 0x34, 0x40);
    CPSi_sha1_result(p, local);

    p = context + 0x3fc;
    CPSi_md5_init(p);
    CPSi_md5_calc(p, context, 0x30);
    CPSi_md5_calc(p, local, 0x14);
    CPSi_md5_result(p, output);
}

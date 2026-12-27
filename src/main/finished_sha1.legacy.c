#include <nitro/cps_hash.h>
#include <nitro/mi.h>

extern char data_02101f18[];
extern char data_02101f20[];

void finished_sha1(void *self, void *output, int a2) {
    char local[0x28];
    unsigned char b = *(unsigned char *)((char *)self + 0x454);
    char *p = (char *)self + 0x2ec;

    if ((b ^ a2) != 0) {
        CPSi_sha1_calc(p, data_02101f18, 4);
    } else {
        CPSi_sha1_calc(p, data_02101f20, 4);
    }
    CPSi_sha1_calc(p, self, 0x30);
    MI_CpuFill8(local, 0x36, 0x28);
    CPSi_sha1_calc(p, local, 0x28);
    CPSi_sha1_result(p, output);
    CPSi_sha1_init(p);
    CPSi_sha1_calc(p, self, 0x30);
    MI_CpuFill8(local, 0x5c, 0x28);
    CPSi_sha1_calc(p, local, 0x28);
    CPSi_sha1_calc(p, output, 0x14);
    CPSi_sha1_result(p, output);
}

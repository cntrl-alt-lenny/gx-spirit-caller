#include <runtime/string.h>

extern int DWC_BACKUPlCheckSsid(void *p);
extern int DWC_BACKUPlCheckAddress(void *p);
extern void DWCi_BACKUPlConvMaskAddr(int a0, void *out);
extern int DWC_BACKUPlCheckIp(void *p, void *buf);
extern char data_020bece4[];

int func_020447d8(void *self) {
    char buf[8];
    unsigned char b;

    b = *(unsigned char *)((char *)self + 0xe7);
    if (b == 0xff) {
        return 1;
    }
    if (b > 2) {
        return 0;
    }
    if (DWC_BACKUPlCheckSsid((char *)self + 0x40) == 0) {
        return 0;
    }
    if (memcmp((char *)self + 0xc0, data_020bece4 + 0x38, 4) != 0) {
        if (DWC_BACKUPlCheckAddress((char *)self + 0xc4) == 0) {
            return 0;
        }
        b = *(unsigned char *)((char *)self + 0xd0);
        if (b > 0x20) {
            return 0;
        }
        DWCi_BACKUPlConvMaskAddr(b, buf);
        if (DWC_BACKUPlCheckIp((char *)self + 0xc0, buf) == 0) {
            return 0;
        }
    }
    if (memcmp((char *)self + 0xc8, data_020bece4 + 0x38, 4) != 0) {
        if (DWC_BACKUPlCheckAddress((char *)self + 0xc8) == 0) {
            if (DWC_BACKUPlCheckAddress((char *)self + 0xcc) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

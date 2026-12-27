#include <nitro/os_time.h>

typedef struct {
    unsigned int ip;
    unsigned char address[6];
    unsigned short tick;
} Entry;

extern unsigned int gOwnIpAddress;
extern Entry data_0219ef90[8];
extern unsigned char data_0219ef9a[];
extern int ip_islocal(unsigned int ip);
extern int is_multicast(unsigned int address);
extern void func_02094688(void *src, void *dst, int n);

void reg_arprequest(void *address, unsigned int ip, int create) {
    unsigned short tick;
    unsigned int i;
    unsigned int chosen;
    unsigned short oldest;
    int age;
    unsigned int offset;

    if (ip == 0x7f000001) {
        return;
    }
    if (ip == gOwnIpAddress) {
        return;
    }
    if (ip_islocal(ip) == 0) {
        return;
    }
    if (is_multicast(ip) != 0) {
        return;
    }
    tick = (unsigned short)(OS_GetTick() >> 16);
    for (i = 0; i < 8; i++) {
        if (data_0219ef90[i].ip == ip) {
            *(unsigned short *)(data_0219ef9a + i * 12) = tick;
            func_02094688(address, data_0219ef90[i].address, 6);
            return;
        }
    }
    if (create == 0) {
        return;
    }
    oldest = 0;
    chosen = 0;
    for (i = 0; i < 8; i++) {
        if (data_0219ef90[i].ip == 0) {
            chosen = i;
            break;
        }
        age = tick - data_0219ef90[i].tick;
        if ((short)age > oldest) {
            chosen = i;
            oldest = age;
        }
    }
    offset = chosen * 12;
    *(unsigned int *)((unsigned char *)data_0219ef90 + offset) = ip;
    func_02094688(address, (unsigned char *)data_0219ef90 + offset + 4, 6);
    *(unsigned short *)(data_0219ef9a + offset) = tick;
}

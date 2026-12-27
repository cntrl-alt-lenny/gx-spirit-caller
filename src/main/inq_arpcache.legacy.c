/* Check the eight cache entries while interrupts are masked. */
#include <nitro/os_irq.h>
#include <nitro/os_time.h>

typedef struct {
    int f0;
    char _pad4[8];
} Entry0219ef90;

extern int is_broadcast(int address);
extern int is_multicast(unsigned int address);
extern int gOwnIpAddress;
extern char data_0219ef2c;
extern char data_02101ea4;
extern Entry0219ef90 data_0219ef90[8];
extern char data_0219ef9a[];

void *inq_arpcache(int address) {
    unsigned int i;
    void *result;
    int saved;

    saved = OS_DisableIrq();
    result = 0;
    if (address == 0x7f000001 || address == gOwnIpAddress) {
        result = &data_0219ef2c;
    } else if (is_broadcast(address) != 0 || is_multicast(address) != 0) {
        result = &data_02101ea4;
    } else {
        for (i = 0; i < 8; i++) {
            if (data_0219ef90[i].f0 == address) {
                long long t = OS_GetTick();

                *(unsigned short *)(data_0219ef9a + i * 0xc) = (unsigned short)(t >> 16);
                result = (char *)&data_0219ef90[i] + 4;
                break;
            }
        }
    }
    OS_RestoreIrq(saved);
    return result;
}

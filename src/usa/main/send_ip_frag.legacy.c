#include <nitro/os_irq.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u32 gOwnIpAddress;
extern u8 data_02101dd8[];
extern u8 data_0219ee4c[];
extern int calc_checksum(int a0, int a1);
extern void send_ether(void *a0, void *a1, int a2, int a3, int a4, unsigned short a5);
extern int is_multicast(unsigned int arg);
extern void func_02094688(void *src, void *dst, int n);
extern void put_in_buffer(void *a, void *b, unsigned char *packet, unsigned int size, void *extra, unsigned int extra_size);
/* The IRQ primitive returns the prior mask in r0, which this caller uses. */
#define SWAP(x) (((x) >> 8) | ((x) << 8))
void send_ip_frag(void *header, u32 prefix, void *data, u32 length, u32 address, u32 offset) {
    u8 *p = header;
    u16 n;
    int mask;
    n = prefix + 0x14 + length;
    *(u16 *)(p - 18) = SWAP(n);
    n = offset;
    *(u16 *)(p - 14) = SWAP(n);
    *(u16 *)(p - 10) = 0;
    mask = calc_checksum((int)(p - 0x14), 0x14);
    *(u16 *)(p - 10) = SWAP(mask);
    if (address != 0x7f000001 && address != gOwnIpAddress) {
        send_ether(p - 0x14, (void *)(prefix + 0x14), (int)data, length, address, 0x800);
    }
    if (address != 0x7f000001 && address != gOwnIpAddress) {
        if (is_multicast(address) == 0) return;
    }
    func_02094688(data_02101dd8, p - 0x1c, 8);
    mask = OS_DisableIrq();
    put_in_buffer(data_0219ee4c, data_0219ee4c, p - 0x1c, prefix + 0x1c, data, length);
    OS_RestoreIrq(mask);
}

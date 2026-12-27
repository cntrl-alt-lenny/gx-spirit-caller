/* send_arprequest: broadcast an ARP request (42-byte frame) for ip. */
#include <nitro/mi.h>

extern void func_02094688(void *a, void *b, int n);
extern void send_packet(char *packet, int size, char *extra, int extraSize);
extern unsigned char data_0219ee4c[];
extern unsigned int gOwnIpAddress;

static inline unsigned short Swap16(int value) { return (value >> 8) | (value << 8); }

void send_arprequest(unsigned int ip) {
    unsigned char buf[0x2a];
    unsigned int own;

    MI_CpuFill8(buf, 0, 0x2a);
    MI_CpuFill8(buf, 0xff, 6);
    func_02094688(data_0219ee4c, buf + 6, 6);
    *(unsigned short *)(buf + 0xc) = 0x608;
    buf[0xf] = 1;
    buf[0x15] = 1;
    buf[0x10] = 8;
    *(unsigned short *)(buf + 0x12) = 0x406;
    func_02094688(data_0219ee4c, buf + 0x16, 6);
    own = gOwnIpAddress;
    *(unsigned short *)(buf + 0x1c) = Swap16((unsigned short)(own >> 16));
    *(unsigned short *)(buf + 0x1e) = Swap16((unsigned short)own);
    *(unsigned short *)(buf + 0x26) = Swap16((unsigned short)(ip >> 16));
    *(unsigned short *)(buf + 0x28) = Swap16((unsigned short)ip);
    send_packet((char *)buf, 0x2a, 0, 0);
}

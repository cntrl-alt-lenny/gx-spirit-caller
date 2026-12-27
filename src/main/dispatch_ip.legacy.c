typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
extern u32 gOwnIpAddress;
extern void (*gCpsFree)(void *);
extern int ip_isme(int address);
extern int calc_checksum(int data, int size);
extern void reg_arprequest(void *address, unsigned int ip, int create);
extern u8 *check_frag(u8 *packet, int *complete);
extern void dispatch_udp(unsigned short *header, unsigned short *packet, unsigned int size);

typedef struct {
    u8 pad[12];
    u16 h0c, h0e, h10, h12;
} Hdr;

extern void dispatch_icmp(Hdr *h, unsigned char *p, int len);
extern void dispatch_tcp(unsigned short *header, unsigned short *packet, int size);

typedef struct {
    u8 versionhl;
    u8 tos;
    u16 total;
    u8 pad[5];
    u8 type;
    u16 checksum;
    u16 src[2], dst[2];
} Packet;

static inline u16 swap16(int x) {
    return (x >> 8) | (x << 8);
}

void dispatch_ip(u8 *packet, u32 len) {
    int complete;
    u8 *p;
    u32 src, dst;
    int size, type;
    u8 *payload;
    u32 hl;
    u16 total;

    src = (swap16(*(u16 *)(packet + 12)) << 16) | swap16(*(u16 *)(packet + 14));
    dst = (swap16(*(u16 *)(packet + 16)) << 16) | swap16(*(u16 *)(packet + 18));
    if (dst != src) {
        if (!ip_isme(dst)) {
            return;
        }
        if (len < swap16(*(u16 *)(packet + 2))) {
            return;
        }
        if (calc_checksum((int)packet, (packet[0] & 15) * 4) != 0xffff) {
            return;
        }
        dst = (swap16(*(u16 *)(packet + 16)) << 16) | swap16(*(u16 *)(packet + 18));
        if (gOwnIpAddress == dst) {
            src = (swap16(*(u16 *)(packet + 12)) << 16) | swap16(*(u16 *)(packet + 14));
            reg_arprequest(packet - 8, src, 1);
        }
    }
    p = check_frag(packet, &complete);
    if (!p) {
        return;
    }
    hl = (((Packet *)p)->versionhl & 15) * 4;
    total = swap16(((Packet *)p)->total);
    type = ((Packet *)p)->type;
    payload = p + hl;
    size = total - hl;
    if (type == 0x11) {
        dispatch_udp((u16 *)p, (u16 *)payload, size);
    } else if (gOwnIpAddress) {
        if (type == 1) {
            dispatch_icmp((Hdr *)p, payload, size);
        } else if (type == 6) {
            dispatch_tcp((u16 *)p, (u16 *)payload, size);
        }
    }
    if (complete) {
        gCpsFree(p - 14);
    }
}

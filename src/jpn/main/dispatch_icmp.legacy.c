/* dispatch_icmp: verify a packet's checksum, check the (byte-swapped)
 * address pair in the header, then dispatch on the packet type (0 or 8). */
typedef struct {
    unsigned char _pad_00[0xc];
    unsigned short h0c;
    unsigned short h0e;
    unsigned short h10;
    unsigned short h12;
} Hdr;
extern int calc_checksum(unsigned char *data, int size);
extern int valid_IP(int source, int destination);
extern void process_icmp_reply(Hdr *header, unsigned char *packet, int size);
extern void reply_icmp(Hdr *self, unsigned char *out, int length);

static inline unsigned short Swap16(int value) { return (value >> 8) | (value << 8); }

void dispatch_icmp(Hdr *h, unsigned char *p, int len) {
    if (calc_checksum(p, len) != 0xffff) {
        return;
    }
    if (valid_IP((Swap16(h->h0c) << 16) | Swap16(h->h0e),
                      (Swap16(h->h10) << 16) | Swap16(h->h12)) == 0) {
        return;
    }
    switch (p[0]) {
    case 0:
        process_icmp_reply(h, p, len);
        break;
    case 8:
        reply_icmp(h, p, len);
        break;
    }
}

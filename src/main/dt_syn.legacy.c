#include <nitro/os_sync.h>

typedef struct sub sub_t;
extern int find_specific_socket(void *a0, void *a1, void *a2);
extern void dt_syn_LISTEN(unsigned short *header, unsigned short *packet, void *connection);
extern sub_t *check_listener(void *r0, void *r1);
extern int valid_IP(int a0, int a1);
static inline unsigned short Swap16(int value) { return (value >> 8) | (value << 8); }
static inline unsigned int Read32(unsigned short *p) { return (Swap16(p[0]) << 16) | Swap16(p[1]); }
void dt_syn(unsigned short *header, unsigned short *packet, void *arg)
{
    sub_t *c;
    if (!valid_IP(Read32(header + 6), Read32(header + 8))) return;
    if (find_specific_socket(header, packet, arg)) return;
    c = check_listener(header, packet);
    if (c != 0) {
        dt_syn_LISTEN(header, packet, c);
        return;
    }
    OS_YieldThread();
    c = check_listener(header, packet);
    if (c != 0) dt_syn_LISTEN(header, packet, c);
}

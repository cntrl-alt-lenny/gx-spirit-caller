#include "../game/sockets.h"
#include <nitro/os_time.h>

#define DNS_HEADER_SIZE 12
#define DNS_TYPE_POINTER 12
#define DNS_TYPE_NETBIOS 0x20
#define DNS_CLASS_INTERNET 1
#define DNS_RCODE_NO_SUCH_NAME 3

/* Numbers in network byte order. */
typedef struct {
    u16 id;
    u16 flags;
    u16 questionCount;
    u16 answerCount;
    u16 authorityCount;
    u16 additionalCount;
    u8 name[48]; /* then the type and class of the question */
} DnsQuery;

extern u8 *dns_skipname(u8 *p);

/* Sends a DNS question and waits up to 15 * 65536 ticks for the answer. An address record gives its
 * address. A pointer record is copied to `out` and gives 1; one larger than `capacity` is not
 * copied and gives 2. Returns 0 without an answer and -1 when the name does not exist or is too
 * long. */
int resolve_common(u8 *name, int type, int id, void *out, unsigned int capacity) {
    DnsQuery query;
    int len;
    u8 *label, *p;
    u8 c;
    int i;
    int result;
    unsigned int start;
    u8 *end;

    query.id = SWAP16(id);
    if (type != DNS_TYPE_NETBIOS) {
        query.flags = 1; /* recursion desired */
    } else {
        query.flags = 0x1001; /* the same, and broadcast */
    }
    query.questionCount = 0x100;
    query.answerCount = 0;
    query.authorityCount = 0;
    query.additionalCount = 0;

    /* Each part of the name between two dots follows a byte with its length. */
    len = 0;
    label = query.name;
    c = *name++;
    p = label + 1;
    while (c != 0) {
        if (c != '.') {
            if (p - (u8 *)&query >= (int)sizeof(DnsQuery)) {
                return -1;
            }
            *p++ = c;
            len++;
        } else {
            *label = len;
            label = p;
            len = 0;
            p++;
        }
        c = *name++;
    }
    *label = len;
    p[0] = 0;
    p[1] = (unsigned int)type >> 8;
    p[2] = type;
    p[3] = 0;
    p[4] = DNS_CLASS_INTERNET;
    CPS_SocWrite((u8 *)&query, p + 5 - (u8 *)&query);
    result = 0;
    start = OS_GetTick() >> 16;
    while (gCpsLinkIsOnFunc() != 0 && result == 0 &&
           (int)((unsigned int)(OS_GetTick() >> 16) - start) < 15) {
        if (CPS_SocGetLength() == 0) {
            Cps_YieldOrSleep();
        } else {
            u8 *q = CPS_SocRead(&len);

            if ((unsigned int)len > DNS_HEADER_SIZE && id == (u16)SWAP16(*(u16 *)q)) {
                int code = q[3] & 15;

                if (code == DNS_RCODE_NO_SUCH_NAME) {
                    result = -1;
                } else if (code == 0) {
                    end = q + len;
                    u16 questions = (q[4] << 8) | q[5];

                    q += DNS_HEADER_SIZE;
                    for (i = questions; i-- != 0;) {
                        q = dns_skipname(q) + 4;
                    }
                    /* A record: name, type, class, 4 bytes time to live, size, data. */
                    while (q < end) {
                        u16 size;

                        q = dns_skipname(q);
                        size = (q[8] << 8) | q[9];
                        if (type == (u16)((q[0] << 8) | q[1])) {
                            if (type != DNS_TYPE_POINTER) {
                                /* The last four bytes of the data. */
                                u8 *a = q + 6;
                                u16 hi = (a[size] << 8) | (a + size)[1];
                                u8 *b = q + 8;
                                u16 lo = (b[size] << 8) | (b + size)[1];

                                result = (hi << 16) | lo;
                            } else if (size <= capacity) {
                                MI_CpuCopyBytes(q + 10, out, size);
                                result = 1;
                            } else {
                                result = 2;
                            }
                            break;
                        }
                        q += size + 10;
                    }
                }
            }
            CPS_SocConsume(len);
        }
    }
    return result;
}

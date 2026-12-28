/* Completes the IP header before `header` and sends one packet or fragment: `prefix` bytes at
 * `header`, then `length` bytes at `data`. Packets to ourselves and to a multicast address also go
 * into our own receive buffer; those to ourselves only there. */
#include <nitro/os_irq.h>

#include "../game/cps.h"

extern u8 gLlcSnapIpHeader[]; /* the LLC and SNAP bytes of an IP frame on the radio link */
extern void send_ether(u8 *packet, int headerSize, u8 *data, int size, u32 address, u16 type);
extern void put_in_buffer(void *source, void *destination, u8 *packet, unsigned int size,
        void *data, unsigned int dataSize);

void send_ip_frag(void *header, u32 prefix, void *data, u32 length, u32 address, u32 fragment) {
    u8 *p = header;
    u16 n;
    int value; /* the checksum, later the interrupt state */

    n = prefix + sizeof(CpsIpHeader) + length;
    ((CpsIpHeader *)p)[-1].totalLength = NET_SWAP16(n);
    n = fragment;
    ((CpsIpHeader *)p)[-1].fragment = NET_SWAP16(n);
    ((CpsIpHeader *)p)[-1].checksum = 0;
    value = calc_checksum(p - sizeof(CpsIpHeader), sizeof(CpsIpHeader));
    ((CpsIpHeader *)p)[-1].checksum = NET_SWAP16(value);
    if (address != CPS_LOOPBACK_ADDRESS && address != gOwnIpAddress) {
        send_ether(p - sizeof(CpsIpHeader), prefix + sizeof(CpsIpHeader), data, length, address,
            ETHER_TYPE_IP);
    }
    if (address != CPS_LOOPBACK_ADDRESS && address != gOwnIpAddress) {
        if (is_multicast(address) == 0) {
            return;
        }
    }
    /* 8 is the size of the bytes at gLlcSnapIpHeader that are used */
    func_02094688(gLlcSnapIpHeader, p - sizeof(CpsIpHeader) - 8, 8);
    value = OS_DisableIrq();
    put_in_buffer(gOwnMacAddress, gOwnMacAddress, p - sizeof(CpsIpHeader) - 8,
        prefix + (sizeof(CpsIpHeader) + 8), data, length);
    OS_RestoreIrq(value);
}

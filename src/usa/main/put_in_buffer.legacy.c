#include "../game/data_strings.h"

#include "../game/cps.h"

#define LLC_SNAP_SIZE 8
#define LLC_SNAP_TYPE 6 /* where the type field starts */

/* A frame in the receive ring: its length in a halfword, then an Ethernet frame. */
#define RING_DESTINATION 2
#define RING_SOURCE (RING_DESTINATION + CPS_MAC_SIZE)
#define RING_TYPE (RING_SOURCE + CPS_MAC_SIZE)

extern u8 *gCPS_ReceiveBuffer;
extern volatile u32 gCpsReceiveBufferSize;
extern volatile u32 gCpsReceiveWriteOffset;
extern volatile u32 gCpsReceiveReadOffset;

/* Stores a frame in the receive ring: its length, the destination and source MAC addresses, then
 * `packet` from its type field on and `data`. Drops it when it is no IP or ARP packet or when the
 * ring is full. */
void put_in_buffer(void *source, void *destination, unsigned char *packet, unsigned int size,
    void *data, unsigned int dataSize) {
    u16 length;
    unsigned int next;

    if (gCPS_ReceiveBuffer == 0) {
        return;
    }
    if (gCpsReceiveBufferSize == 0) {
        return;
    }
    if (size + dataSize < LLC_SNAP_SIZE) {
        return;
    }
    if (size + dataSize > LLC_SNAP_SIZE + 1500) {
        return;
    }
    if (packet[0] != gLlcSnapIpHeader[0]) {
        return;
    }
    if (packet[1] != gLlcSnapIpHeader[1]) {
        return;
    }
    if (packet[2] != gLlcSnapIpHeader[2]) {
        return;
    }
    if (packet[LLC_SNAP_TYPE] != ETHER_TYPE_IP >> 8) {
        return;
    }
    if (packet[LLC_SNAP_TYPE + 1] != (ETHER_TYPE_IP & 0xff) &&
        packet[LLC_SNAP_TYPE + 1] != (ETHER_TYPE_ARP & 0xff)) {
        return;
    }
    /* The stored bytes, rounded up to an even number. */
    length = (size + dataSize + RING_TYPE - LLC_SNAP_TYPE + 1) & ~1;
    next = gCpsReceiveWriteOffset + length;
    if (gCpsReceiveWriteOffset < gCpsReceiveReadOffset) {
        if (gCpsReceiveReadOffset <= next) {
            return;
        }
    }
    if (next == gCpsReceiveBufferSize) {
        next = 0;
        if (gCpsReceiveReadOffset == 0) {
            return;
        }
    } else if (next > gCpsReceiveBufferSize) {
        next = length;
        if (gCpsReceiveReadOffset <= length) {
            return;
        }
    }
    if (gCpsReceiveWriteOffset + length > gCpsReceiveBufferSize) {
        /* A length of 0 sends the reader back to the start. */
        if (gCpsReceiveBufferSize - gCpsReceiveWriteOffset >= 2) {
            *(u16 *)(gCPS_ReceiveBuffer + gCpsReceiveWriteOffset) = 0;
        }
        gCpsReceiveWriteOffset = 0;
    }
    *(u16 *)(gCPS_ReceiveBuffer + gCpsReceiveWriteOffset) = length;
    MI_CpuCopyBytes(destination, gCPS_ReceiveBuffer + gCpsReceiveWriteOffset + RING_DESTINATION,
                  CPS_MAC_SIZE);
    MI_CpuCopyBytes(source, gCPS_ReceiveBuffer + gCpsReceiveWriteOffset + RING_SOURCE, CPS_MAC_SIZE);
    MI_CpuCopyBytes(packet + LLC_SNAP_TYPE,
                  gCPS_ReceiveBuffer + gCpsReceiveWriteOffset + RING_TYPE, size - LLC_SNAP_TYPE);
    if (data != 0 && dataSize != 0) {
        MI_CpuCopyBytes(data,
                      gCPS_ReceiveBuffer + gCpsReceiveWriteOffset + (RING_TYPE - LLC_SNAP_TYPE) +
                          size,
                      dataSize);
    }
    gCpsReceiveWriteOffset = next;
}

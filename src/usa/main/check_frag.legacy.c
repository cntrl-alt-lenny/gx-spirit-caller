/* Collects IP fragments. Returns the packet itself when it is not a fragment, the rebuilt packet
 * when this was the last missing piece, else NULL. For a rebuilt packet *complete is 1 and the
 * caller frees the block, which starts sizeof(CpsEtherHeader) before the packet. */
#include "../game/network_packets.h"
#include <nitro/os_time.h>

#include "../game/cps.h"

extern CpsReassembly gIpFragments[CPS_REASSEMBLY_COUNT];

u8 *check_frag(u8 *packet, int *complete) {
    u16 id;
    u32 offset, header;
    CpsReassembly *empty = NULL;
    CpsReassembly *entry;
    u32 address, fragment, size, total, last;
    u32 count, end, i, j, covered;

    *complete = 0;
    fragment = Net_Swap16(((CpsIpHeader *)packet)->fragment);
    if (!(fragment & (IP_MORE_FRAGMENTS | IP_FRAGMENT_OFFSET))) {
        return packet;
    }
    header = (packet[0] & 15) * 4;
    address = Net_Read32(((CpsIpHeader *)packet)->source);
    id = ((CpsIpHeader *)packet)->id;
    for (i = 0, entry = gIpFragments; i < CPS_REASSEMBLY_COUNT; i++, entry++) {
        if (entry->count && entry->source == address && entry->id == id) {
            break;
        }
        if (!entry->count && !empty) {
            empty = entry;
        }
    }
    size = Net_Swap16(((CpsIpHeader *)packet)->totalLength) - header;
    offset = fragment & IP_FRAGMENT_OFFSET;
    total = size + offset * 8;
    if (i == CPS_REASSEMBLY_COUNT) {
        if (!empty || total > CPS_REASSEMBLY_SIZE) {
            return NULL;
        }
        entry = empty;
        empty->buffer = gCpsAlloc(header + (sizeof(CpsEtherHeader) + CPS_REASSEMBLY_SIZE));
        if (!empty->buffer) {
            return NULL;
        }
        empty->source = address;
        empty->id = id;
        empty->end = 0;
        empty->tick = (unsigned int)(OS_GetTick() >> 16);
        empty->payload = empty->buffer + sizeof(CpsEtherHeader) + header;
        MI_CpuCopyBytes(packet, empty->buffer + sizeof(CpsEtherHeader), header);
    }
    if (entry->count == CPS_FRAGMENT_COUNT || total > CPS_REASSEMBLY_SIZE) {
        entry->count = 0;
        gCpsFree(entry->buffer);
        return NULL;
    }
    last = offset + ((size + 7) >> 3);
    if (!(fragment & IP_MORE_FRAGMENTS)) {
        entry->length = total;
        entry->end = last;
    }
    entry->starts[entry->count] = offset;
    entry->ends[entry->count] = last;
    entry->count++;
    MI_CpuCopyBytes(packet + header, entry->payload + offset * 8, size);
    end = entry->end;
    if (!end) {
        return NULL;
    }
    count = entry->count;
    covered = 0;
    j = 0;
    while (j < count) {
        if (entry->starts[j] <= covered && covered < entry->ends[j]) {
            covered = entry->ends[j];
            j = 0;
        } else {
            j++;
        }
    }
    if (covered < end) {
        return NULL;
    }
    packet = entry->buffer + sizeof(CpsEtherHeader);
    ((CpsIpHeader *)packet)->totalLength =
        Net_Swap16((u16)(entry->length + ((packet[0] & 15) * 4)));
    entry->count = 0;
    *complete = 1;
    return packet;
}

#include "../game/sockets.h"
#include <nitro/os_time.h>

#define READ_BE32(p) \
    (((unsigned int)(u16)(((p)[0] << 8) | (p)[1]) << 16) | (u16)(((p)[2] << 8) | (p)[3]))

extern int maccmp(const unsigned short *left, const unsigned short *right); /* 0 when equal */

/* Waits for the answer to a DHCP message, longer with each attempt (from 0), and stores what its
 * options say. Returns DHCP_RESPONSE_... */
int dhcp_analyze_response(unsigned int transactionId, int attempt) {
    int len;
    int result;
    unsigned int start;
    int limit;

    limit = (attempt + 1) * 15; /* in units of 65536 ticks */
    start = OS_GetTick() >> 16;
    result = DHCP_RESPONSE_NONE;
    while (gCpsLinkIsOnFunc() != 0 && result == DHCP_RESPONSE_NONE &&
           (int)((unsigned int)(OS_GetTick() >> 16) - start) < limit) {
        if (CPS_SocGetLength() == 0) {
            Cps_YieldOrSleep();
        } else {
            u8 *p = CPS_SocRead(&len);

            if ((unsigned int)len > 0xf0 && ((DhcpMessage *)p)->op == DHCP_REPLY &&
                transactionId ==
                    ((unsigned int)(u16)SWAP16(((DhcpMessage *)p)->transactionId[0]) << 16 |
                     (u16)SWAP16(((DhcpMessage *)p)->transactionId[1])) &&
                maccmp((u16 *)((DhcpMessage *)p)->hardwareAddress, (u16 *)gOwnMacAddress) == 0) {
                u8 *end;
                unsigned int address;

                address = READ_BE32(((DhcpMessage *)p)->yourAddress);
                end = p + len;
                result = DHCP_RESPONSE_OTHER;
                if (((DhcpMessage *)p)->cookie[0] == 0x63 &&
                    ((DhcpMessage *)p)->cookie[1] == 0x82 &&
                    ((DhcpMessage *)p)->cookie[2] == 0x53) {
                    DhcpMessage *message = (DhcpMessage *)p;

                    p += 0xf0;
                    if (message->cookie[3] == 0x63) {
                        /* An option: its number, the size of its data, the data. 0 is padding. */
                        u8 option;
                        while (p < end && (option = *p++) != DHCP_OPTION_END) {
                            if (option != 0) {
                                switch (option) {
                                case DHCP_OPTION_SUBNET_MASK:
                                    gSubnetMask = READ_BE32(p + 1);
                                    break;
                                case DHCP_OPTION_ROUTER:
                                    gGatewayIpAddress = READ_BE32(p + 1);
                                    break;
                                case DHCP_OPTION_NAME_SERVERS:
                                    if (*p < 8) {
                                        gDnsServers[1] = 0;
                                    } else {
                                        gDnsServers[1] = READ_BE32(p + 5);
                                    }
                                    gDnsServers[0] = READ_BE32(p + 1);
                                    break;
                                case DHCP_OPTION_LEASE_TIME:
                                    gDhcpLeaseTime = READ_BE32(p + 1);
                                    break;
                                case DHCP_OPTION_MESSAGE_TYPE:
                                    switch (p[1]) {
                                    case DHCP_OFFER:
                                        result = DHCP_RESPONSE_OFFER;
                                        gDhcpRequestedIpAddress = address;
                                        break;
                                    case DHCP_ACK:
                                        result = DHCP_RESPONSE_ACK;
                                        gOwnIpAddress = address;
                                        break;
                                    }
                                    break;
                                case DHCP_OPTION_SERVER_ID:
                                    gDhcpServerAddress = READ_BE32(p + 1);
                                    break;
                                }
                                p += *p + 1;
                            }
                        }
                    }
                }
            }
            CPS_SocConsume(len);
        }
    }
    return result;
}

#include <game/sockets.h>
#include <nitro/mi.h>

#define MAC_ADDRESS_SIZE 6

extern char gDhcpHostName[]; /* "NintendoDS" */

static inline u16 swap(u16 x) {
    return SWAP16(x);
}

/* Writes the part that all our DHCP messages share, under a new random transaction number.
 * Returns where further options go; the caller ends the list. */
u8 *dhcp_setcommon(u8 *buffer, int messageType, unsigned int *transactionId) {
    DhcpMessage *message = (DhcpMessage *)buffer;
    unsigned int id;

    MI_CpuFill8(message, 0, 0xec);
    *(u16 *)&message->op = 0x101; /* op 1, a request; hardwareType 1, Ethernet */
    message->hardwareSize = MAC_ADDRESS_SIZE;
    gCpsRandom.state = gCpsRandom.multiplier * gCpsRandom.state + gCpsRandom.increment;
    id = gCpsRandom.state >> 32;
    if (transactionId) {
        *transactionId = id;
    }
    message->transactionId[0] = swap((u16)(id >> 16));
    message->transactionId[1] = swap((u16)id);
    message->clientAddress[0] = swap((u16)(gOwnIpAddress >> 16));
    message->clientAddress[1] = swap((u16)gOwnIpAddress);
    MI_CpuCopyBytes(gOwnMacAddress, message->hardwareAddress, MAC_ADDRESS_SIZE);
    *(u16 *)&message->cookie[0] = 0x8263;
    *(u16 *)&message->cookie[2] = 0x6353;
    *(u16 *)&message->options[0] = 0x100 | DHCP_OPTION_MESSAGE_TYPE; /* and its size, 1 */
    message->options[2] = messageType;
    message->options[3] = DHCP_OPTION_CLIENT_ID;
    message->options[4] = 7;
    message->options[5] = 1; /* Ethernet */
    MI_CpuCopyBytes(gOwnMacAddress, &message->options[6], MAC_ADDRESS_SIZE);
    message->options[12] = DHCP_OPTION_HOST_NAME;
    message->options[13] = 10;
    MI_CpuCopyBytes(gDhcpHostName, &message->options[14], 10);
    message->options[24] = DHCP_OPTION_PARAMETER_LIST;
    message->options[25] = 3;
    message->options[26] = DHCP_OPTION_SUBNET_MASK;
    message->options[27] = DHCP_OPTION_ROUTER;
    message->options[28] = DHCP_OPTION_NAME_SERVERS;
    return &message->options[29];
}

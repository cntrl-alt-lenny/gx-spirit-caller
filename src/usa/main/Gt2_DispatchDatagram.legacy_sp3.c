#include <runtime/string.h>

#include "../game/datagrams.h"

extern int gGt2MessageMagic;
extern int Gt2_HandleControlMessage(Gt2Connection *connection, int type, unsigned char *packet,
                                    int size);

/* Handles one datagram that has arrived. One from an address without a connection is first offered
 * to the game (unknownPeer); if that does not take it, only a challenge opens a connection, and only
 * if the game listens for connections. */
int Gt2_DispatchDatagram(Gt2Socket *socket, unsigned char *data, int size, int address,
                         unsigned short port) {
    Gt2Connection *connection;
    int isForGame;
    int hasMagic;
    Gt2Connection *current;
    int type;

    connection = Gt2_FindConnection(socket, address, port);
    if (socket->receivedDatagram != 0) {
        if (Gt2_NotifyPacket(socket, connection, address, port, 0, data, size, 0) == 0) {
            return 0;
        }
    }
    if (size > 2 && memcmp(data, &gGt2MessageMagic, 2) == 0) {
        hasMagic = 1;
    } else {
        hasMagic = 0;
    }
    if (connection == 0) {
        if (Gt2_HandleUnknownSender(socket, address, port, data, size, &isForGame) == 0) {
            return 0;
        }
        if (isForGame != 0) {
            return 1;
        }
        if (hasMagic == 0 || data[2] != GT2_MESSAGE_CHALLENGE) {
            if (hasMagic == 0 || data[2] != GT2_MESSAGE_CLOSED) {
                if (Gt2_SendDisconnectNotice(socket, address, port) == 0) {
                    return 0;
                }
            }
            return 1;
        }
        if (socket->connectAttempt == 0) {
            return 1;
        }
        {
            int result = Gt2_CreateIncomingConnection(socket, &connection, address, port);

            if (result != 0) {
                if (result != GT2_DUPLICATE_ADDRESS) {
                    if (Gt2_SendDisconnectNotice(socket, address, port) == 0) {
                        return 0;
                    }
                }
                return 1;
            }
        }
    }
    current = connection;
    if (current->state == GT2_STATE_CLOSED) {
        if (hasMagic == 0 || data[2] != GT2_MESSAGE_CLOSED) {
            if (Gt2_NotifyPeerOfDisconnect(current) == 0) {
                return 0;
            }
        }
        return 1;
    }
    /* The magic bytes twice: the game's own data (see Gt2_SendUnreliableData). */
    if (hasMagic != 0 && size >= 4) {
        if (memcmp(data + 2, &gGt2MessageMagic, 2) == 0) {
            data += 2;
            size -= 2;
            hasMagic = 0;
        }
    }
    if (hasMagic == 0) {
        if (Gt2_DeliverUnreliableMessage(current, data, size) != 0) return 1;
        return 0;
    }
    type = data[2];
    if (type < 0) {
        if (Gt2_CloseOnProtocolError(current) != 0) return 1;
        return 0;
    }
    if (type < 8) {
        if (Gt2_HandleReliableMessage(current, type, data, size) != 0) return 1;
        return 0;
    }
    if (Gt2_HandleControlMessage(current, type, data, size) != 0) return 1;
    return 0;
}

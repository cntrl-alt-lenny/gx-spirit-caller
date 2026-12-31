#include "../game/sockets.h"

/* Takes a free command packet and fills its head; 0 if there is none. `wait` also tells whether
 * to wait for a free one. */
CommandPacket *SOCLi_CreateCommandPacket(CommandCallback callback, Socket *socket, int wait) {
    CommandPacket *packet = SOCLi_AllocCommandPacket(wait);

    if (packet == 0) {
        return packet;
    }
    packet->callback = callback;
    packet->socket = socket;
    packet->reply = 0;
    packet->socketType = socket->type;
    packet->wait = wait;
    return packet;
}

/* Gt2_HandleAck: an acknowledgement carries the number the other side expects next, in 2 bytes;
 * any other length is a protocol error. Both booleanize the callee's result. */
#include "../game/datagrams.h"

extern unsigned int Gt2_ReadBigEndian16(unsigned char *data, int offset);

int Gt2_HandleAck(Gt2Connection *connection, unsigned char *data, int size) {
    unsigned int nextExpected;
    if (size == 2) goto L_110;

    return Gt2_CloseOnProtocolError(connection) != 0;

L_110:
    nextExpected = Gt2_ReadBigEndian16(data, 0);
    return Gt2_DropAcknowledgedMessages(connection, nextExpected) != 0;
}

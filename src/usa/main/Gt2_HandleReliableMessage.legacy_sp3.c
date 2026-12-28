#include "../game/datagrams.h"

/* A reliable message has arrived. The expected one is handled, with those that waited for it; one
 * that was handled before is only acknowledged again; a later one is kept. */
int Gt2_HandleReliableMessage(Gt2Connection *connection, int type, unsigned char *data,
                              int size) {
    int sequence;
    int isOutOfMemory;
    int nextExpected;

    if (size < GT2_HEADER_SIZE) {
        return Gt2_CloseOnProtocolError(connection) != 0;
    }
    sequence = Gt2_ReadBigEndian16(data, 3);
    nextExpected = Gt2_ReadBigEndian16(data, 5);
    if (Gt2_DropAcknowledgedMessages(connection, nextExpected) == 0) {
        return 0;
    }
    if (sequence == connection->receiveSequence) {
        Gt2_ScheduleAck(connection);
        if (Gt2_DispatchOrderedMessage(connection, type, data + GT2_HEADER_SIZE,
                                       size - GT2_HEADER_SIZE)
            == 0) {
            return 0;
        }
        return Gt2_DeliverQueuedMessages(connection) != 0;
    }
    if (Gt2_CompareSequences(sequence, connection->receiveSequence) < 0) {
        Gt2_ScheduleAck(connection);
        return 1;
    }
    if (Gt2_BufferOutOfOrderMessage(connection, type, sequence, data + GT2_HEADER_SIZE,
                                    size - GT2_HEADER_SIZE, &isOutOfMemory)
        == 0) {
        return 0;
    }
    if (isOutOfMemory != 0) {
        if (Gt2_CloseOutOfMemory(connection) == 0) {
            return 0;
        }
    }
    return 1;
}

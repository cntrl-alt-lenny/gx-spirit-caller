#include "../game/datagrams.h"

/* Keeps a message that arrived before an earlier one, unless it is kept already, and asks the
 * other side for the missing ones before it. *isOutOfMemory is set to 1 if there is no room, else
 * to 0; it is not set when asking fails and 0 is returned. */
int Gt2_BufferOutOfOrderMessage(Gt2Connection *connection, int type, int sequence, void *data,
                                int size, int *isOutOfMemory) {
    int count = DArray_GetCount(connection->earlyMessages);
    int i;

    for (i = 0; i < count; i++) {
        Gt2EarlyMessage *message = DArray_GetItem(connection->earlyMessages, i);

        if (message->sequence == sequence) {
            *isOutOfMemory = 0;
            return 1;
        }
        if (Gt2_CompareSequences(message->sequence, sequence) > 0) {
            break;
        }
    }

    if (Gt2_GetBufferSpace(&connection->receiveBuffer) < size) {
        *isOutOfMemory = 1;
        return 1;
    }

    {
        Gt2EarlyMessage added;

        added.offset = connection->receiveBuffer.len;
        added.size = size;
        added.type = type;
        added.sequence = (unsigned short)sequence;
        DArray_InsertSorted(connection->earlyMessages, &added, Gt2_CompareMessageSerials);
    }

    if (count + 1 != DArray_GetCount(connection->earlyMessages)) {
        *isOutOfMemory = 1;
        return 1;
    }

    Gt2_AppendBytes(&connection->receiveBuffer, data, size);

    if (count == 0) {
        if (Gt2_RequestRetransmission(connection, connection->receiveSequence, (unsigned short)(sequence - 1))
            != 0) {
            goto done;
        }
        return 0;
    } else {
        Gt2EarlyMessage *previous;
        unsigned short lastSequence =
            ((Gt2EarlyMessage *)DArray_GetItem(connection->earlyMessages, count))->sequence;

        /* Not the last one: the messages before it have been asked for already. */
        if (lastSequence != sequence) {
            goto done;
        }

        previous = DArray_GetItem(connection->earlyMessages, count - 1);

        if ((unsigned short)Gt2_CompareSequences(sequence, previous->sequence) <= 1) {
            goto done;
        }

        if (Gt2_RequestRetransmission(connection, (unsigned short)(previous->sequence + 1),
                          (unsigned short)(sequence - 1))
            == 0) {
            return 0;
        }
    }

done:
    *isOutOfMemory = 0;
    return 1;
}

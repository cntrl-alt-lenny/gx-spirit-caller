#include "../game/network_text.h"

#include <runtime/string.h>

/* The header of a message: the size in 4 bytes, the type in 2, then 2 characters of the tag. */
void DwcData_WriteMessageHeader(char *header, int type, int size) {
    struct MessageHeader {
        int size;
        unsigned short type;
        char tag[2];
    } *message = (struct MessageHeader *)header;

    strncpy(message->tag, gDwcDataMessageTag, sizeof(message->tag));
    message->type = type;
    message->size = size;
}

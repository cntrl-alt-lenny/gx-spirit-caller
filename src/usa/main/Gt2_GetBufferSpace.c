#include "../game/datagrams.h"

/* The bytes that still fit into the buffer. */
int Gt2_GetBufferSpace(Gt2Buffer *buffer) {
    return buffer->size - buffer->len;
}

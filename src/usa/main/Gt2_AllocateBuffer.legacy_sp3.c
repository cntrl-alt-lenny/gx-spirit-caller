#include "../game/peer_socket.h"
#include "../game/datagrams.h"

int Gt2_AllocateBuffer(char *storage, int size) {
    Gt2Buffer *buffer = (Gt2Buffer *)storage;

    buffer->data = GsMem_Alloc(size);
    if (buffer->data == 0) {
        return 0;
    }
    buffer->size = size;
    return 1;
}

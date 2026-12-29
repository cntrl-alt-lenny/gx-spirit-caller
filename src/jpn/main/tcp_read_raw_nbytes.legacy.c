/* Reads `size` bytes from the connection. Returns 0, or -1 when it ends before that. */
#include "../game/cps.h"

int tcp_read_raw_nbytes(void *destination, int size, CpsSocket *socket) {
    int length;

    do {
        u8 *data = CPSi_TcpReadRaw(&length, socket);

        if (length == 0) {
            return -1;
        }
        if ((unsigned int)length > (unsigned int)size) {
            length = size;
        }
        MI_CpuCopyBytes(data, destination, length);
        CPSi_SocConsumeRaw(length, socket);
        size -= length;
        destination = (char *)destination + length;
    } while (size > 0);
    return 0;
}

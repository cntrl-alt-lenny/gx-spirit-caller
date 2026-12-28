extern int Gs_GetSocketOptionStub(int socket, int level, int option, void *value, int *size);

/* The numbers are those of BSD sockets. */
#define SOL_SOCKET 0xffff
#define SO_RCVBUF 0x1002

/* Asks for the size of the receive buffer; see Gs_GetSocketOptionStub: the answer is always 0. */
int Gs_GetReceiveBufferSize(int socket) {
    int value;
    int size = sizeof(value);

    if (Gs_GetSocketOptionStub(socket, SOL_SOCKET, SO_RCVBUF, &value, &size) == -1) {
        return -1;
    }
    return value;
}

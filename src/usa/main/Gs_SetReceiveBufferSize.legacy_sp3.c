extern int Gs_SetSocketOptionStub(int sock, int level, int name, void *val, int len);

int Gs_SetReceiveBufferSize(int sock, int size) {
    return Gs_SetSocketOptionStub(sock, 0xffff, 0x1002, &size, 4) != -1;
}

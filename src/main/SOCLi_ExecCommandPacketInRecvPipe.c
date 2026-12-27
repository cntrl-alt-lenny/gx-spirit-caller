extern int SOCLi_ExecCommandPacket(void *self, char *);

int SOCLi_ExecCommandPacketInRecvPipe(int *p, void *packet) {
    return SOCLi_ExecCommandPacket(*(void **)((char *)p + 0x64), packet);
}

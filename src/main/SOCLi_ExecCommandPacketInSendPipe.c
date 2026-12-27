extern int SOCLi_ExecCommandPacket(void *self, char *);

int SOCLi_ExecCommandPacketInSendPipe(int *p, void *packet) {
    return SOCLi_ExecCommandPacket(*(void **)((char *)p + 0x68), packet);
}

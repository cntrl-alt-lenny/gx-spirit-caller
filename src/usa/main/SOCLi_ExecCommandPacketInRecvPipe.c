/* SOCLi_ExecCommandPacketInRecvPipe: thunk — `SOCLi_ExecCommandPacket(*(int *)(p + 0x64))`. */

extern int SOCLi_ExecCommandPacket(int v);

int SOCLi_ExecCommandPacketInRecvPipe(int *p, int unused1) {
    return SOCLi_ExecCommandPacket(*(int *)((char *)p + 0x64));
}

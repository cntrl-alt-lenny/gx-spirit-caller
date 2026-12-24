/* SOCLi_ExecCommandPacketInSendPipe: thunk — `SOCLi_ExecCommandPacket(*(int *)(p + 0x68))`. */

extern int SOCLi_ExecCommandPacket(int v, int);

int SOCLi_ExecCommandPacketInSendPipe(int *p, int arg1) {
    return SOCLi_ExecCommandPacket(*(int *)((char *)p + 0x68), arg1);
}

typedef struct {
    void *field_0;
    void *field_4;
    void *field_8;
    signed char field_c;
    unsigned char field_d;
} Obj_0206bf94_t;

extern Obj_0206bf94_t *SOCLi_CreateCommandPacket(void *callback, char *socket, int wait);
extern int SOCLi_BindCallBack(void *self);
/* The original caller also passes the request in r1. */
extern int SOCLi_ExecCommandPacketInRecvPipe(int *p, void *packet);

int SOCLi_ExecBindCommand(char *self) {
    Obj_0206bf94_t *result = SOCLi_CreateCommandPacket((void *)SOCLi_BindCallBack, self,
        *(signed char *)(self + 0x72));
    if (result == 0) {
        return -0x21;
    }
    *(unsigned short *)((char *)result + 0x10) = *(unsigned short *)(self + 0x74);
    *(unsigned short *)((char *)result + 0x12) = *(unsigned short *)(self + 0x76);
    *(int *)((char *)result + 0x14) = *(int *)(self + 0x78);
    *(short *)(self + 0x70) |= 2;
    return SOCLi_ExecCommandPacketInRecvPipe((int *)self, result);
}

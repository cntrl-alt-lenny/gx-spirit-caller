/* SOCL_CreateSocket: build via SOCLi_StartupSocket, make a command packet with
 * SOCLi_CreateSocketCallBack as its callback, then compose through func_0206be28. */

extern void *SOCLi_StartupSocket(void *param0);
extern void *SOCLi_CreateCommandPacket(void *callback, void *socket, int wait);
extern int func_0206be28(void *a, void *b);
extern int SOCLi_CreateSocketCallBack(void *outer);

int SOCL_CreateSocket(void *param0) {
    void *r4 = SOCLi_StartupSocket(param0);
    if (r4 == 0) {
        return ~0x30;
    }
    void *p = SOCLi_CreateCommandPacket((void *)SOCLi_CreateSocketCallBack, r4, 1);
    func_0206be28(r4, p);
    return (int)r4;
}

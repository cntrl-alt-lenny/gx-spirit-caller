/* SOC_ReceiveBuffer: StyleA -> 6-arg helper(a0,a1,a2,0,0,a3). */
extern int SOCLi_ReadFrom(void *socket, int buffer, int size, unsigned short *port,
        unsigned int *addr, int flags);
int SOC_ReceiveBuffer(void *a0, int a1, int a2, int a3) {
    return SOCLi_ReadFrom(a0, a1, a2, 0, 0, a3);
}

#include <nitro/cps_soc.h>

extern void CPS_SocRegister(void *arg0);
extern void CPS_SocDup(void *dst);
extern void CPS_SetUdpCallback(int a);
extern int SOCLi_UdpRecvCallback(void *src, unsigned int size, void *arg);

int SOCLi_CreateSocketCallBack(void *outer) {
    char *self = *(char **)((char *)outer + 0x4);
    CPS_SocRegister(self);
    signed char code = *(signed char *)(self + 0x73);
    char *ctx = *(char **)(self + 0x68);
    switch (code) {
        case 0:
        case 4:
            CPS_SocDup(ctx + 0x20);
            CPS_SocUse();
            break;
        case 1:
            CPS_SocUse();
            CPS_SocDatagramMode();
            CPS_SetUdpCallback((int)SOCLi_UdpRecvCallback);
            break;
        case 2:
            CPS_SocDatagramMode();
            break;
        case 3:
            break;
    }
    *(unsigned short *)(self + 0x70) = 1;
    return 0;
}

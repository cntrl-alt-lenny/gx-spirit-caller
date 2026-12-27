#include <nitro/cps_soc.h>

typedef unsigned char u8;
typedef unsigned int u32;
extern void func_02070e90(int a0, int a1, int a2);
extern u8 *dhcp_setcommon(u8 *buf, int type, u32 *out);
extern int pad_mem(int value, unsigned minimum, int dst, unsigned used);
extern unsigned int CPS_SocWrite(int data, int size);
extern int data_0219ee0c;
extern u8 data_0219f182[];

void dhcp_release_server(void) {
    u8 *p;
    int base;
    CPS_SocUse();
    CPS_SocDatagramMode();
    func_02070e90(0x44, 0x43, data_0219ee0c);
    base = (int)data_0219f182;
    p = dhcp_setcommon((u8 *)base, 7, 0);
    *p++ = 0xff;
    p = (u8 *)pad_mem(0, 0x12c, (int)p, (int)p - base);
    CPS_SocWrite((int)base, (int)p - base);
    CPS_SocRelease();
}



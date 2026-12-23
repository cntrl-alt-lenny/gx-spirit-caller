#include <nitro/cps_soc.h>
#include <nitro/mi.h>

extern void *data_0219ecd8;
extern void CPS_SocRegister(void *arg0);
extern int CPS_Resolve(void *arg0);

int SOCL_Resolve(void *arg0) {
    unsigned char buf[0x64];
    void *ptr;
    int result;
    void *vtable;

    if (arg0 == 0) {
        return 0;
    }
    vtable = data_0219ecd8;
    ptr = ((void *(*)(int))(*(void **)((char *)vtable + 0x18)))(0xfd0);
    if (ptr == 0) {
        return 0;
    }
    MI_CpuFill8(buf, 0, 0x64);
    *(void **)(buf + 0x40) = ptr;
    *(int *)(buf + 0x3c) = 0xb68;
    *(void **)(buf + 0x4c) = (char *)ptr + 0xb68;
    *(int *)(buf + 0x48) = 0x466;
    CPS_SocRegister(buf);
    result = CPS_Resolve(arg0);
    CPS_SocUnRegister();
    vtable = data_0219ecd8;
    ((void (*)(void *))(*(void **)((char *)vtable + 0x1c)))(ptr);
    return result;
}

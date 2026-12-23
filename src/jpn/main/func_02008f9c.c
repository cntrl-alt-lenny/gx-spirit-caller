#include <nitro/os_cache.h>
#include <nitro/os_lock.h>

typedef struct { int pad; unsigned int error; } State;
extern State data_02104e5c;
extern void *func_02007214(void);
extern int func_02007224(void *a, void *b);
extern void func_02020fb4(void);
/* Original passes only the handle to these four-argument thunks. */
extern int func_0209bee0();
extern int func_0209bef0();
extern void *CARD_IsEnabled(void);
extern int CARDi_RequestStreamCommand(int,int,int,int,int,int,int,int,int);
extern void func_02008c68(int,int,int);
int func_02008f9c(int slot, signed char *p) {
    int handle;
    unsigned int address;
    unsigned int header[2];
    int status;
    int zero;
    if (CARD_IsEnabled() != 0) {
        handle = OS_GetLockID();
        if (handle != -3) {
            address = (slot << 9) + 0x10000;
            func_0209bef0((unsigned short)handle);
            if (p != 0 && p[1] != 0) {
                header[0] = 0x59475243;
                header[1] = func_02007224(p, (void *)0x124);
                DC_StoreRange(header,8);
                DC_StoreRange(p,0x124);
                data_02104e5c.error |= !CARDi_RequestStreamCommand(0,(int)&status,4,0,0,0,6,1,0);
                if (data_02104e5c.error == 0) {
                    data_02104e5c.error |= !CARDi_RequestStreamCommand((int)header,address,8,0,0,0,7,10,2);
                    if (data_02104e5c.error == 0) {
                        data_02104e5c.error |= !CARDi_RequestStreamCommand((int)p,address+8,0x124,0,0,0,7,10,2);
                    }
                }
            } else {
                zero = 0;
                data_02104e5c.error |= !CARDi_RequestStreamCommand((int)&zero,address,4,0,0,0,7,10,2);
            }
            func_0209bee0(handle & 0xffff);
            OS_ReleaseLockID((unsigned int)handle << 16 >> 16);
        }
    }
    if (data_02104e5c.error == 0) func_02008c68(0,slot,1);
    if (func_02007214() != 0) func_02020fb4();
    return data_02104e5c.error == 0;
}



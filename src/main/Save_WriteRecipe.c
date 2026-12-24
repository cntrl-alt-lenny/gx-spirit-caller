#include <nitro/os_cache.h>
#include <nitro/os_lock.h>

typedef struct { int pad; unsigned int error; } State;
extern State gSaveState;
extern void *Save_HasError(void);
extern int Save_GetChecksum(void *a, void *b);
extern void ErrorScreen_HaltOnWrite(void);
extern void func_0209bfd4(int lock_id);
extern void func_0209bfe4(int lock_id);
extern void *CARD_IsEnabled(void);
extern int CARDi_RequestStreamCommand(int,int,int,int,int,int,int,int,int);
extern void Recipe_SetAvailable(int,int,int);
int Save_WriteRecipe(int slot, signed char *p) {
    int handle;
    unsigned int address;
    unsigned int header[2];
    int status;
    int zero;
    if (CARD_IsEnabled() != 0) {
        handle = OS_GetLockID();
        if (handle != -3) {
            address = (slot << 9) + 0x10000;
            func_0209bfe4((unsigned short)handle);
            if (p != 0 && p[1] != 0) {
                header[0] = 0x59475243;
                header[1] = Save_GetChecksum(p, (void *)0x124);
                DC_StoreRange(header,8);
                DC_StoreRange(p,0x124);
                gSaveState.error |= !CARDi_RequestStreamCommand(0,(int)&status,4,0,0,0,6,1,0);
                if (gSaveState.error == 0) {
                    gSaveState.error |= !CARDi_RequestStreamCommand((int)header,address,8,0,0,0,7,10,2);
                    if (gSaveState.error == 0) {
                        gSaveState.error |= !CARDi_RequestStreamCommand((int)p,address+8,0x124,0,0,0,7,10,2);
                    }
                }
            } else {
                zero = 0;
                gSaveState.error |= !CARDi_RequestStreamCommand((int)&zero,address,4,0,0,0,7,10,2);
            }
            func_0209bfd4(handle & 0xffff);
            OS_ReleaseLockID((unsigned int)handle << 16 >> 16);
        }
    }
    if (gSaveState.error == 0) Recipe_SetAvailable(0,slot,1);
    if (Save_HasError() != 0) ErrorScreen_HaltOnWrite();
    return gSaveState.error == 0;
}



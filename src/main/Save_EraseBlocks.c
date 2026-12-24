#include <nitro/os_lock.h>

extern void *CARD_IsEnabled(void);
extern void func_0209bfe4(int lock_id);
extern void func_0209bfd4(int lock_id);
extern int CARDi_RequestStreamCommand(int,int,int,int,int,int,int,int,int);
extern void *Save_HasError(void);
extern void ErrorScreen_HaltOnWrite(void);
typedef struct { int pad; unsigned int error; } State;
extern State gSaveState;
int Save_EraseBlocks(void) {
    int handle;
    int header;

    int i;
    unsigned int address;
    if (CARD_IsEnabled()) {
        handle = OS_GetLockID();
        if (handle != -3) {
            int zeros[4] = {0,0,0,0};
            func_0209bfe4((unsigned short)handle);
            gSaveState.error |= !CARDi_RequestStreamCommand(0,(int)&header,4,0,0,0,6,1,0);
            for (i=0,address=0x20000; i<8; i++) {
                gSaveState.error |= !CARDi_RequestStreamCommand((int)zeros,address,16,0,0,0,7,10,2);
                address += 0x4000;
            }
            func_0209bfd4(handle & 0xffff);
            OS_ReleaseLockID((unsigned int)handle << 16 >> 16);
        }
    }
    if (Save_HasError()) ErrorScreen_HaltOnWrite();
    return gSaveState.error == 0;
}



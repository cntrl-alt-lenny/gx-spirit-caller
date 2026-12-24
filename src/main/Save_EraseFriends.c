#include <nitro/os_lock.h>

extern void *CARD_IsEnabled(void);
/* The original calls these thunks with only r0 initialized. */
extern void func_0209bfe4(int lock_id);
extern void func_0209bfd4(int lock_id);
extern int CARDi_RequestStreamCommand(int,int,int,int,int,int,int,int,int);
extern void *Save_HasError(void);
extern void ErrorScreen_HaltOnWrite(void);
extern int gSaveState[];

int Save_EraseFriends(void) {
    int id;
    if (CARD_IsEnabled()) {
        id = OS_GetLockID();
        if (id != -3) {
            unsigned int a;
            func_0209bfe4((unsigned short)id);
            if ((gSaveState[1] |= !CARDi_RequestStreamCommand(0, (int)(char *)&a, 4, 0, 0, 0, 6, 1, 0)) == 0) {
                a = 0;
                gSaveState[1] |= !CARDi_RequestStreamCommand((int)&a, 0x8000, 4, 0, 0, 0, 7, 10, 2);
            }
            func_0209bfd4(id & 0xffff);
            OS_ReleaseLockID((unsigned int)id << 16 >> 16);
        }
    }
    if (Save_HasError()) ErrorScreen_HaltOnWrite();
    return gSaveState[1] == 0;
}

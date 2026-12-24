#include <nitro/os_lock.h>

extern void *CARD_IsEnabled(void);
extern int Save_GetChecksum(void *a, void *b);
extern void func_0209bef0(int lock_id);
extern void func_0209bee0(int lock_id);
extern int CARDi_RequestStreamCommand(int, int, int, int, int, int, int, int, int);
extern void *Save_HasError(void);
extern void ErrorScreen_HaltOnWrite(void);
extern int gSaveState[];

int Save_WriteFriends(void *p) {
    int id;
    unsigned int header[2];
    unsigned int a;

    if (CARD_IsEnabled()) {
        id = OS_GetLockID();
        if (id != -3) {
            header[0] = 0x59474652;
            header[1] = Save_GetChecksum(p, (void *)0x13b0);
            func_0209bef0((unsigned short)id);
            if ((gSaveState[1] |= !CARDi_RequestStreamCommand(0, (int)(char *)&a, 4, 0, 0, 0, 6, 1, 0)) == 0) {
                if ((gSaveState[1] |= !CARDi_RequestStreamCommand((int)header, 0x8000, 8, 0, 0, 0, 7, 10, 2)) == 0) {
                    gSaveState[1] |= !CARDi_RequestStreamCommand((int)p, 0x8008, 0x13b0, 0, 0, 0, 7, 10, 2);
                }
            }
            func_0209bee0(id & 0xffff);
            OS_ReleaseLockID((unsigned int)id << 16 >> 16);
        }
    }
    if (Save_HasError()) ErrorScreen_HaltOnWrite();
    return gSaveState[1] == 0;
}

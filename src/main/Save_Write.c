#include <nitro/os_lock.h>

extern void Scene_RecordCurrent(void);
extern int Task_PostLocked(void *, int, int);
extern void Task_InvokeLocked(void *);
extern unsigned int func_02094b24(unsigned char *, unsigned int, unsigned char *);
extern int Save_GetChecksum(void *, void *);
extern void *Save_HasError(void);
extern void *CARD_IsEnabled(void);
extern void func_0209bfe4(int lock_id);
extern void func_0209bfd4(int lock_id);
extern int CARDi_RequestStreamCommand(int,int,int,int,int,int,int,int,int);
extern void ErrorScreen_HaltOnWrite(void);
extern unsigned char gSave[];
typedef struct { int a, error, c, count; } State;
extern State gSaveState;
extern int data_020c3f48[];
typedef struct { int magic, count, size, crc; } Header;
int Save_Write(void)
{
    int task;
    int status;
    int error;
    Header h;
    int handle;
    int address;
    unsigned char *p;
    Scene_RecordCurrent();
    task = Task_PostLocked((void *)0x1b0c,4,0);
    h.magic = 0x59474454;
    h.count = ++data_020c3f48[2];
    p = (unsigned char *)task;
    h.size = func_02094b24(gSave,0x1b0c,(unsigned char *)task);
    if (h.size == 0) {
        h.size = 0x1b0c;
        p = gSave;
    }
    h.crc = Save_GetChecksum(p,(void *)h.size);
    if (CARD_IsEnabled() != 0) {
        handle = OS_GetLockID();
        if (handle != -3) {
            func_0209bfe4(handle & 0xffff);
            error = gSaveState.error |= !CARDi_RequestStreamCommand(0,(int)&status,4,0,0,0,6,1,0);
            for (status = 0; status < 2 && error == 0; status++) {
                gSaveState.count++;
                address = gSaveState.count % 8;
                address = (address << 14) + 0x20000;
                error = gSaveState.error |= !CARDi_RequestStreamCommand((int)&h,address,16,0,0,0,7,10,2);
                if (error) break;
                error = gSaveState.error |= !CARDi_RequestStreamCommand((int)p,address+16,h.size,0,0,0,7,10,2);
                if (error) break;
            }
            func_0209bfd4((unsigned short)handle);
            OS_ReleaseLockID((unsigned short)handle);
        }
    }
    Task_InvokeLocked((void *)task);
    if (Save_HasError()) ErrorScreen_HaltOnWrite();
    return gSaveState.error == 0;
}




#include <nitro/mi.h>
#include <nitro/os_lock.h>

typedef unsigned int u32;
typedef struct { int f0, error, f8, slot; } State;
typedef struct { u32 magic, value, size, crc; } Header;
extern int gSaveState[];
extern unsigned char gSave[];
extern int data_020c3f48[];
extern int Save_Exists(void);
extern int Save_DeleteAll(void);
extern void *CARD_IsEnabled(void);
extern void func_0209bfe4(int lock_id);
extern void func_0209bfd4(int lock_id);
extern int Save_GetChecksum(void *a, void *b);
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_InvokeLocked(void *p);
extern int CARDi_RequestStreamCommand(int,int,int,int,int,int,int,int,int);
extern void Save_FindRecipes(void);
extern void *Save_HasError(void);
extern void ErrorScreen_HaltOnRead(void);
int Save_Read(void) {
    Header h;
    int success = 0;
    u32 lock;
    int i;
    int slot;
    int valid;
    int buffer;
    int address;
    if (Save_Exists() && CARD_IsEnabled()) {
        lock = OS_GetLockID();
        if (lock != -3) {
            func_0209bfe4((unsigned short)lock);
            for (i=0; i<8 && gSaveState[1]==0; i++) {
                slot = (gSaveState[3]-i+8)%8;
                address = (slot<<14)+0x20000;
                gSaveState[1] |= CARDi_RequestStreamCommand(address,(int)&h,16,0,0,0,6,1,0)==0;
                if (gSaveState[1]==0 && h.magic==0x59474454) {
                    valid=1;
                    if (h.size>0x1b0c) valid=0;
                    else {
                        buffer = Task_PostLocked(h.size,4,0);
                        gSaveState[1] |= CARDi_RequestStreamCommand(address+16,buffer,h.size,0,0,0,6,1,0)==0;
                        if (h.size==0x1b0c) {
                            if(h.crc!=Save_GetChecksum((void *)buffer,h.size)) valid=0;
                            else MIi_CpuCopy16(buffer,(int)gSave,h.size);
                        } else {
                            if ((*(u32 *)buffer>>8)==0x1b0c && h.crc==Save_GetChecksum((void *)buffer,h.size))
                                MI_UncompressLZ8((void *)buffer,gSave);
                            else valid=0;
                        }
                        Task_InvokeLocked((void *)buffer);
                    }
                    if(gSaveState[1]==0 && valid) {
                        u32 value = h.value;
                        gSaveState[3]=slot;
                        data_020c3f48[2]=value;
                        success=1;
                        break;
                    }
                }
            }
            func_0209bfd4(lock & 0xffff);
            OS_ReleaseLockID(lock);
            if(success) Save_FindRecipes();
        }
    }
    if(Save_HasError()) ErrorScreen_HaltOnRead();
    if(!success) {
        gSaveState[3]=-1;
        Save_DeleteAll();
        return 1;
    }
    return gSaveState[1]==0;
}







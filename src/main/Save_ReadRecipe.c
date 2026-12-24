#include <nitro/os_cache.h>
#include <nitro/os_lock.h>

typedef struct { int pad; unsigned int error; } State;
extern State gSaveState;
extern void *Save_HasError(void);
/* The second argument is the byte count (0x124 in the original). */
extern int Save_GetChecksum(void *a, unsigned int size);
extern void ErrorScreen_HaltOnRead(void);
extern void func_0209bfd4(int lock_id);
extern void func_0209bfe4(int lock_id);
extern void *CARD_IsEnabled(void);
extern int CARDi_RequestStreamCommand(int,int,int,int,int,int,int,int,int);
typedef struct {
    signed char pad0;
    signed char valid;
    char pad2[26];
    unsigned int a,b,c;
} Save;
int Save_ReadRecipe(int slot, Save *p) {
    int result = 0;
    int handle;
    unsigned int address;
    unsigned int header[2];
    int zero;

    if (CARD_IsEnabled() != 0) {
        handle = OS_GetLockID();
        if (handle != -3) {
            address = (slot << 9) + 0x10000;
            func_0209bfe4((unsigned short)handle);
            DC_FlushRange(header, 8);
            DC_FlushRange(p, 0x124);
            gSaveState.error |= !CARDi_RequestStreamCommand(address, (int)header, 8, 0, 0, 0, 6, 1, 0);
            if (gSaveState.error == 0 && header[0] == 0x59475243) {
                gSaveState.error |= !CARDi_RequestStreamCommand(address + 8, (int)p, 0x124, 0, 0, 0, 6, 1, 0);
                if (gSaveState.error == 0) {
                    if (p->valid && p->a <= 0x50 && p->c <= 0x1e && p->b <= 0xf && Save_GetChecksum(p, 0x124) == header[1]) {
                        result = 1;
                    } else {
                        zero = 0;
                        CARDi_RequestStreamCommand((int)&zero, address, 4, 0, 0, 0, 7, 10, 2);
                    }
                }
            }
            func_0209bfd4(handle & 0xffff);
            OS_ReleaseLockID((unsigned int)handle << 16 >> 16);
        }
    }
    if (Save_HasError() != 0) ErrorScreen_HaltOnRead();
    return result;
}








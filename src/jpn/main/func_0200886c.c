#include <nitro/os_lock.h>

extern void func_02000d0c(void);
extern int Task_PostLocked(void *, int, int);
extern void Task_InvokeLocked(void *);
extern unsigned int func_02094a30(unsigned char *, unsigned int, unsigned char *);
extern int func_02007224(void *, void *);
extern void *func_02007214(void);
extern void *CARD_IsEnabled(void);
/* The original supplies only the handle to these four-argument thunks. */
extern int func_0209bef0();
extern int func_0209bee0();
extern int CARDi_RequestStreamCommand(int,int,int,int,int,int,int,int,int);
extern void func_02020fb4(void);
extern unsigned char data_02104e6c[];
typedef struct { int a, error, c, count; } State;
extern State data_02104e5c;
extern int data_020c3f48[];
typedef struct { int magic, count, size, crc; } Header;
int func_0200886c(void)
{
    int task;
    int status;
    int error;
    Header h;
    int handle;
    int address;
    unsigned char *p;
    func_02000d0c();
    task = Task_PostLocked((void *)0x1b0c,4,0);
    h.magic = 0x59474454;
    h.count = ++data_020c3f48[2];
    p = (unsigned char *)task;
    h.size = func_02094a30(data_02104e6c,0x1b0c,(unsigned char *)task);
    if (h.size == 0) {
        h.size = 0x1b0c;
        p = data_02104e6c;
    }
    h.crc = func_02007224(p,(void *)h.size);
    if (CARD_IsEnabled() != 0) {
        handle = OS_GetLockID();
        if (handle != -3) {
            func_0209bef0(handle & 0xffff);
            error = data_02104e5c.error |= !CARDi_RequestStreamCommand(0,(int)&status,4,0,0,0,6,1,0);
            for (status = 0; status < 2 && error == 0; status++) {
                data_02104e5c.count++;
                address = data_02104e5c.count % 8;
                address = (address << 14) + 0x20000;
                error = data_02104e5c.error |= !CARDi_RequestStreamCommand((int)&h,address,16,0,0,0,7,10,2);
                if (error) break;
                error = data_02104e5c.error |= !CARDi_RequestStreamCommand((int)p,address+16,h.size,0,0,0,7,10,2);
                if (error) break;
            }
            func_0209bee0((unsigned short)handle);
            OS_ReleaseLockID((unsigned short)handle);
        }
    }
    Task_InvokeLocked((void *)task);
    if (func_02007214()) func_02020fb4();
    return data_02104e5c.error == 0;
}




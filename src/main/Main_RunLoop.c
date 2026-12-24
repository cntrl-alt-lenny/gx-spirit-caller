#include <nitro/gx.h>
#include <nitro/os_sync.h>
#include <nitro/pm.h>

typedef struct {
    char pad[0x308];
    void (*callback)(void);
    int f30c, f310, f314;
    int (*poll)(void);
    int f31c, f320, f324, f328, f32c, f330, f334, f338, f33c, f340;
} State;
typedef struct { char pad[0x5a]; unsigned short keys; } Input;
extern State data_02103da4[];
extern Input data_02104ba4;
extern int gSave[];
extern void Keys_Update(void);
extern void Touch_Update(void);
extern void Overlay_RunRequest(void);
extern void Wireless_Update(void);
extern void func_02031d98(void);
extern void *Sleep_IsDisabled(void);
extern int Link_GetKind(void);
extern void PM_GoSleepMode(int,int,int);
extern unsigned int OS_GetConsoleType(void);
extern void Wireless_Shutdown(void);
extern void func_02093820(void);
extern void OS_Sleep(unsigned int);
extern void OS_ResetSystem(void *);
extern void func_0200a9f4(void);
extern int LoadQueue_Run(int);
extern int func_0200c0e4(void);
extern int func_0200c2f8(void);
extern int func_02010b08(void);
extern int func_0200c594(void);
void Main_RunLoop(void) {
    int count, old, pending;
    for (;;) {
        Keys_Update();
        Touch_Update();
        Overlay_RunRequest();
        Wireless_Update();
        func_02031d98();
        if ((*(unsigned short *)0x027fffa8 & 0x8000) >> 15) {
            PM_SetLCDPower(0);
            if (Sleep_IsDisabled() == 0 && Link_GetKind() == 0) {
                PM_GoSleepMode(12,0,0);
                GX_DispOn();
            }
        } else {
            PM_SetLCDPower(1);
        }
        if (data_02103da4->callback) data_02103da4->callback();
        if (Link_GetKind() == 0) {
            if ((data_02104ba4.keys & 0x30c) == 0x30c) {
                if (data_02103da4->f320 && (OS_GetConsoleType() & 0xf0000000) == 0x80000000) {
                    Wireless_Shutdown();
                    func_02093820();
                    func_02093820();
                    func_02093820();
                    PM_SetLCDPower(0);
                    OS_Sleep(300);
                    OS_ResetSystem((void *)1);
                }
            } else data_02103da4->f320 = 1;
        }
        func_0200a9f4();
        LoadQueue_Run(1);
        OS_SleepThread(0);
        old = gSave[0];
        count = data_02103da4->f334;
        data_02103da4->f31c = 0;
        data_02103da4->f338 = count - 1;
        data_02103da4->f334 = 0;
        old += count;
        data_02103da4->f340++;
        pending = data_02103da4->f328;
        gSave[0] = old;
        if (pending) {
            while (func_0200c0e4() || func_0200c2f8()) {}
            data_02103da4->f328 = 0;
        }
        if (data_02103da4->f324) {
            while (func_02010b08() || func_0200c594() || LoadQueue_Run(2) || LoadQueue_Run(1)) {}
            data_02103da4->f324 = 0;
        } else {
            while ((int)*(volatile unsigned short *)0x04000006 >= 191 && (int)*(volatile unsigned short *)0x04000006 < 208) {
                if (data_02103da4->poll && data_02103da4->poll()) break;
                if (!func_02010b08() && !func_0200c594() && !LoadQueue_Run(2)) break;
            }
        }
    }
}

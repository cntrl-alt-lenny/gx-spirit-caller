#include <nitro/gx.h>
#include <nitro/os_sync.h>
#include <nitro/pm.h>

#include "../game/main_loop.h"

extern struct {
    char pad00[0x5a];
    u16 held;                       /* gKeys.held */
} data_02104ac4;
extern void Keys_Update(void);
extern void Touch_Update(void);
extern void Overlay_RunRequest(void);
extern void Wireless_Update(void);
extern void Task_RunQueues(void);
extern int Sleep_IsDisabled(void);
extern int Link_GetKind(void);
extern void PM_GoSleepMode(int, int, int);
extern unsigned int OS_GetConsoleType(void);
extern void Wireless_Shutdown(void);
extern void OS_Sleep(unsigned int delay);
extern void OS_ResetSystem(u32);
extern void Sound_UpdatePlaybackThunk(void);
extern int LoadQueue_Run(int mode);
extern int Object3d_MovePendingTexture(void);
extern int Object3d_MovePendingPalette(void);
extern int TextureVram_ProcessUpload(void);
extern int Object3d_UploadAdjustedPalette(void);

/* Tick the scene, sleep until vertical blank, then spend the remaining time on loads. */
void Main_RunLoop(void) {
    int elapsed, playTime, pending;

    for (;;) {
        Keys_Update();
        Touch_Update();
        Overlay_RunRequest();
        Wireless_Update();
        Task_RunQueues();
        if ((*(unsigned short *)0x027fffa8 & 0x8000) >> 15) {
            PM_SetLCDPower(0);
            if (Sleep_IsDisabled() == 0 && Link_GetKind() == 0) {
                PM_GoSleepMode(12, 0, 0);
                GX_DispOn();
            }
        } else {
            PM_SetLCDPower(1);
        }
        if (data_02103cc4->shared.scene) {
            data_02103cc4->shared.scene();
        }
        if (Link_GetKind() == 0) {
            if ((data_02104ac4.held & RESET_KEYS) == RESET_KEYS) {
                if (data_02103cc4->shared.resetEnabled &&
                    (OS_GetConsoleType() & 0xf0000000) == 0x80000000) {
                    Wireless_Shutdown();
                    func_0209372c();
                    func_0209372c();
                    func_0209372c();
                    PM_SetLCDPower(0);
                    OS_Sleep(300);
                    OS_ResetSystem(1);
                }
            } else {
                data_02103cc4->shared.resetEnabled = 1;
            }
        }
        Sound_UpdatePlaybackThunk();
        LoadQueue_Run(1);
        OS_SleepThread(0);
        playTime = gSave.playTime;
        elapsed = data_02103cc4->shared.vblanks;
        data_02103cc4->shared.interruptFlags = 0;
        data_02103cc4->shared.extraFrames = elapsed - 1;
        data_02103cc4->shared.vblanks = 0;
        playTime += elapsed;
        data_02103cc4->shared.frame++;
        pending = data_02103cc4->shared.unk020;
        gSave.playTime = playTime;
        if (pending) {
            while (Object3d_MovePendingTexture() || Object3d_MovePendingPalette()) {}
            data_02103cc4->shared.unk020 = 0;
        }
        if (data_02103cc4->shared.unk01c) {
            while (TextureVram_ProcessUpload() || Object3d_UploadAdjustedPalette() || LoadQueue_Run(2) || LoadQueue_Run(1)) {}
            data_02103cc4->shared.unk01c = 0;
        } else {
            while ((int)REG_SCANLINE >= 191 && (int)REG_SCANLINE < 208) {
                if (data_02103cc4->shared.poll && data_02103cc4->shared.poll()) {
                    break;
                }
                if (!TextureVram_ProcessUpload() && !Object3d_UploadAdjustedPalette() && !LoadQueue_Run(2)) {
                    break;
                }
            }
        }
    }
}

#include <nitro/gx.h>
#include <nitro/os_sync.h>
#include <nitro/pm.h>

#include "../game/main_loop.h"

/* The word the other processor fills with the X and Y buttons and the lid. */
#define KEYS_FROM_ARM7 (*(u16 *)0x027fffa8)
#define LID_CLOSED 0x8000

/* LoadQueue_Run: read the next file, or only copy one that is in memory. */
enum { LOADS_READ = 1, LOADS_COPY = 2 };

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
extern void OS_ResetSystem(unsigned int arg);
extern void Sound_UpdatePlaybackThunk(void);
extern int LoadQueue_Run(int mode);
extern int Object3d_MovePendingTexture(void);
extern int Object3d_MovePendingPalette(void);
extern int TextureVram_ProcessUpload(void);
extern int Object3d_UploadAdjustedPalette(void);

/* Ticks the scene, sleeps until vertical blank, then spends the remaining time on loads. */
void Main_RunLoop(void) {
    int elapsed, playTime, pending;

    for (;;) {
        Keys_Update();
        Touch_Update();
        Overlay_RunRequest();
        Wireless_Update();
        Task_RunQueues();
        if ((KEYS_FROM_ARM7 & LID_CLOSED) >> 15) {
            PM_SetLCDPower(0);
            if (Sleep_IsDisabled() == 0 && Link_GetKind() == 0) {
                PM_GoSleepMode(12, 0, 0);
                GX_DispOn();
            }
        } else {
            PM_SetLCDPower(1);
        }
        if (gMainThread->shared.scene) {
            gMainThread->shared.scene();
        }
        /* Soft reset: only without a link, and only after a frame in which not all of its keys were
         * held. */
        if (Link_GetKind() == 0) {
            if ((data_02104ac4.held & RESET_KEYS) == RESET_KEYS) {
                if (gMainThread->shared.resetEnabled &&
                    (OS_GetConsoleType() & 0xf0000000) == 0x80000000) {
                    Wireless_Shutdown();
                    Os_WaitForVBlank();
                    Os_WaitForVBlank();
                    Os_WaitForVBlank();
                    PM_SetLCDPower(0);
                    OS_Sleep(300);
                    OS_ResetSystem(1);
                }
            } else {
                gMainThread->shared.resetEnabled = 1;
            }
        }
        Sound_UpdatePlaybackThunk();
        LoadQueue_Run(LOADS_READ);
        OS_SleepThread(0);
        playTime = gSave.playTime;
        elapsed = gMainThread->shared.vblanks;
        gMainThread->shared.interruptFlags = 0;
        gMainThread->shared.extraFrames = elapsed - 1;
        gMainThread->shared.vblanks = 0;
        playTime += elapsed;
        gMainThread->shared.frame++;
        pending = gMainThread->shared.vramMovesPending;
        gSave.playTime = playTime;
        if (pending) {
            while (Object3d_MovePendingTexture() || Object3d_MovePendingPalette()) {}
            gMainThread->shared.vramMovesPending = 0;
        }
        if (gMainThread->shared.finishLoads) {
            /* Finish all uploads and loads before the next tick. */
            while (TextureVram_ProcessUpload() || Object3d_UploadAdjustedPalette() ||
                LoadQueue_Run(LOADS_COPY) || LoadQueue_Run(LOADS_READ)) {}
            gMainThread->shared.finishLoads = 0;
        } else {
            /* Upload while the screens are not being drawn. */
            while ((int)REG_SCANLINE >= 191 && (int)REG_SCANLINE < 208) {
                if (gMainThread->shared.poll && gMainThread->shared.poll()) {
                    break;
                }
                if (!TextureVram_ProcessUpload() && !Object3d_UploadAdjustedPalette() &&
                    !LoadQueue_Run(LOADS_COPY)) {
                    break;
                }
            }
        }
    }
}

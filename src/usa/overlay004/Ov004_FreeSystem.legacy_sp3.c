#include "../game/display_load.h"
#include "ov004_wifi.h"

/* Ends all parts and gives the hardware back to the game. */
void Ov004_FreeSystem(void) {
    GX_DispOff();
    REG_DB_DISPCNT &= ~DISPLAY_ON;
    Ov004_ResetPowerLed();
    Ov004_EndInput();
    Ov004_RestoreIrqMaskAndVBlankHandler();
    Ov004_EndSound();
    Ov004_FreeSpriteLists();
    Ov004_FreeOam();
    Ov004_FreeFonts();
    Ov004_FreeFades();
    Ov004_CloseArchive();
    Ov004_FreeTasks();
    Ov004_DestroyHeap();
    Ov004_RestoreVideoBanks();
}

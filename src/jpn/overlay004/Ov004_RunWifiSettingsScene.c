#include "game/card_files.h"
#include "../game/ov004_core.h"

extern CardFiles gOv004_CardDataWork;
extern char gOv004_FontMemory[FONT_MEMORY_SIZE];
/* The two turn main's sound off and on again. */
extern void Sound_Stop(void);
extern void Sound_Start(void);
extern int Interrupts_DisableAll(void);                 /* turns all interrupts off */
extern void VBlank_StartInterrupt(void);                /* and on, with the game's vertical blank */
extern void Dwc_CloseConnection(void);
extern void Dwc_SelectAuthServer(int sel);
extern int Ov004_RunSettingsProgram(int heap, int language, int options);
#define PROGRAM_HEAP_SIZE 0x40000

/* The program's own numbers for languages and options (ov004_setup_ui.h). */
enum {
    PROGRAM_JAPANESE, PROGRAM_ENGLISH, PROGRAM_FRENCH, PROGRAM_GERMAN, PROGRAM_ITALIAN,
    PROGRAM_SPANISH
};
#define PROGRAM_OPTION_JAPANESE 0x10
#define PROGRAM_OPTION_USA 0x20

/* Saves the game, hands the whole console over to Nintendo's program, and takes it back. */
int Ov004_RunWifiSettingsScene(void) {
    int options;
    int language;
    int heap;

    MI_CpuFill8(&gOv004_Scene, 0, sizeof(gOv004_Scene));
    gOv004_Scene.fade = 16;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -gOv004_Scene.fade);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -gOv004_Scene.fade);
    REG_POWCNT1 |= LCD_SWAP;
    Screen_Reset();
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    REG_DB_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~WINDOWS_MASK;
    Text_LoadFontsTo(4, gOv004_FontMemory, FONT_MEMORY_SIZE);
    Text_SetLanguage(gSave.language);
    CardData_SetWork(&gOv004_CardDataWork);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    GXS_SetGraphicsMode(0);
    REG_DB_DISPCNT |= DISPLAY_ON;
    Ov004_LoadDialog(&gOv004_Dialog);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG2 | PLANE_BG3 | PLANE_OBJ, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
    Save_Write();
    Ov004_CloseDialog(&gOv004_Dialog);
    Sound_Stop();
    Interrupts_DisableAll();
    Dwc_CloseConnection();
    options = 1;
    language = PROGRAM_ENGLISH;
    heap = (int)Memory_AllocForGroup(PROGRAM_HEAP_SIZE, 4, 0);
    Dwc_SelectAuthServer(2);
    switch (gSharedState.version) {
    case 0:
        options = PROGRAM_OPTION_JAPANESE;
        break;
    case 1:
        options = PROGRAM_OPTION_USA;
        break;
    case 2:
        options = 0;
        break;
    }
    switch (gSave.language) {
    case LANGUAGE_JAPANESE:
        language = PROGRAM_JAPANESE;
        break;
    case LANGUAGE_ENGLISH:
        language = PROGRAM_ENGLISH;
        break;
    case LANGUAGE_GERMAN:
        language = PROGRAM_GERMAN;
        break;
    case LANGUAGE_FRENCH:
        language = PROGRAM_FRENCH;
        break;
    case LANGUAGE_ITALIAN:
        language = PROGRAM_ITALIAN;
        break;
    case LANGUAGE_SPANISH:
        language = PROGRAM_SPANISH;
        break;
    }
    if (language == PROGRAM_JAPANESE) {
        options = PROGRAM_OPTION_JAPANESE;
    } else if (options == PROGRAM_OPTION_JAPANESE) {
        options = 0;
    }
    Ov004_RunSettingsProgram(heap, language, options);
    Memory_FreeBlock((void *)heap);
    VBlank_StartInterrupt();
    Sound_Start();
    Os_WaitForVBlank();
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    return 1;
}

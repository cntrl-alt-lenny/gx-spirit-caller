#include "../game/mail_tables.h"
#include "../game/system_calls.h"
#include "../game/save_io.h"

/* The label inside sceneStack is only an address base. Direct level stores shift it
 * by 16 bytes, and computing it from gSave changes the store order. */
extern u16 data_0210585c[0x35];
#define PLAYER_LEVEL(member) data_0210585c[(SAVE_OFFSET(member) - 0x9f0) / sizeof(u16)]

void Save_ResetData(void) {
    unsigned int language;

    MI_CpuFill8(&gSave, 0, SAVE_BYTES);
    SysWork_Init();

    PLAYER_LEVEL(level) = 1;
    PLAYER_LEVEL(wifiLevel) = 1;
    SAVE_STATE.data.points = 500;

    language = Save_GetConsoleLanguage();
    SAVE_STATE.data.language = language;

    Save_SetOwnerName();

    SAVE_SPLIT_INT(0xff0, shopDay) = -1;

    Save_SetStarterDeck();
    Mail_ResetOpen();
    Mail_SendSpecial(2);
    Mail_SendSpecial(1);
    Mail_SendSpecial(0);
    Save_ResetFlags();
}

#include "game/mail_tables.h"
#include "game/system_calls.h"
#include "game/save_io.h"

void Save_ResetData(void) {
    unsigned int language;

    MI_CpuFill8(&gSave, 0, SAVE_BYTES);
    SysWork_Init();

    SAVE_STATE.data.level = 1;
    SAVE_STATE.data.wifiLevel = 1;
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
    Save_ResetLooks();
}

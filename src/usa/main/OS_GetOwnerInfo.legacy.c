#include "../game/owner_info.h"
#include "game/console_settings.h"
#include <nitro/mi.h>

#define CONSOLE_SETTINGS ((ConsoleSettings *)0x027ffc80)

/* Both text buffers are copied in full, with their lengths stored separately. */
void OS_GetOwnerInfo(OwnerInfo *out) {
    ConsoleSettings *settings = CONSOLE_SETTINGS;

    out->language = settings->language;
    out->colour = settings->unk02_0;
    out->birthday[0] = settings->birthday[0];
    out->birthday[1] = settings->birthday[1];
    out->nicknameLength = settings->nicknameLength;
    out->textLength = settings->textLength;
    MIi_CpuCopy16(settings->nickname, out->nickname, sizeof(out->nickname));
    MIi_CpuCopy16(settings->text, out->text, sizeof(out->text));
}

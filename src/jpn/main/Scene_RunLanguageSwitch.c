#include "../game/scene2d.h"

int Scene_RunLanguageSwitch(void) {
    unsigned short language = (unsigned short)((gSave.language + 1) % LANGUAGES);
    gSave.language = language;
    return 1;
}

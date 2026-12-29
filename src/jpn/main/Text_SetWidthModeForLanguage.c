#include "../game/text.h"

void Text_SetWidthModeForLanguage(int language) {
    gTextSettings.halfWidth = (language > LANGUAGE_JAPANESE) ? 1 : 0;
}

#include "../game/text.h"

void Text_SetLanguage(int language) {
    gTextSettings.halfWidth = (language > LANGUAGE_JAPANESE) ? 1 : 0;
}

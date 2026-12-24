#include "../game/ov006_core.h"

int Ov006_TurnPackTextPage(PackInfo *info) {
    if (Ov006_HasMorePackText(info) != 0) {
        Ov006_DrawInfoPackText(info, 1);
        PLAY_SOUND(SOUND_CARD_OPEN);
    }
    return 1;
}

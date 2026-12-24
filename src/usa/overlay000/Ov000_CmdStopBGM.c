#include "../game/ov000_story.h"

int Ov000_CmdStopBGM(void) {
    Sound_FadeOut(SOUND_GROUP(0), 0);
    return 1;
}

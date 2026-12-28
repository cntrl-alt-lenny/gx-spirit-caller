#include "../game/ov000_story.h"

int Ov000_CmdStopBGM(int *args) {
    Sound_FadeOut(SOUND_GROUP(0), 0);
    return 1;
}

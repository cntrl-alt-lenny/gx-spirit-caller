/* One frame of both portraits. The mouth of whoever a script chose moves while a text runs. */
#include "../game/ov000_story.h"

void Ov000_UpdatePortraits(void) {
    Portrait *portrait;
    u32 i;
    int talking = gOv000_Script_StateBase.state.speaker;

    for (portrait = gOv000_Portraits, i = 0; i < PORTRAITS; i++, portrait++) {
        if (talking & 1) {
            if (Ov000_IsTextRunning()) {
                portrait->talking = 1;
            } else {
                portrait->talking = 0;
            }
        }
        talking >>= 1;
        Ov000_UpdatePortrait(portrait);
        Ov000_DrawPortrait(portrait);
    }
}

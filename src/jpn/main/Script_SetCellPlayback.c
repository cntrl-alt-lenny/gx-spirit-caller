#include "../game/script_layers.h"
#include "../game/script_objects.h"

/* A negative index sets every animation of this sprite. */
int Script_SetCellPlayback(ScriptSprite *sprite, int paused, int playbackFlags, int index,
    int startFrame) {
    unsigned int frame = startFrame;
    unsigned short flags;
    unsigned short pauseValue;
    unsigned short frameIndex;
    struct CellAnimation *cell;
    ScriptCellSet *set = &sprite->animated.set;
    int i;

    if (index < 0) {
        i = 0;
        if (i < sprite->animated.data.animationCount) {
            frameIndex = (unsigned short)frame;
            pauseValue = (unsigned short)paused;
            flags = (unsigned short)playbackFlags;
            do {
                cell = set->cellAnimations[i];
                CellAnimation_SetFrame(cell, frameIndex);
                CellAnimation_SetActive(cell, 1);
                set->paused[i] = pauseValue;
                set->playbackFlags[i] = flags;
                i++;
            } while (i < sprite->animated.data.animationCount);
        }
    } else {
        cell = set->cellAnimations[index];
        CellAnimation_SetFrame(cell, (unsigned short)frame);
        CellAnimation_SetActive(cell, 1);
        set->paused[index] = paused;
        set->playbackFlags[index] = playbackFlags;
    }
    return 1;
}

/* WinWave(width, frames): shakes the window. */
#include "../game/ov000_story.h"

int Ov000_CmdWinWave(int *args) {
    Ov000_StartWindowWave(args[0], args[1]);
    return 1;
}

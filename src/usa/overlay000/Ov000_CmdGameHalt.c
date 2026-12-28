#include "../game/ov000_story.h"

int Ov000_CmdGameHalt(int *args) {
    OS_Halt();
    return 1;
}

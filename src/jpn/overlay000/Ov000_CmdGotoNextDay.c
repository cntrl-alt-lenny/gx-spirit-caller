#include "../game/ov000_story.h"

int Ov000_CmdGotoNextDay(int *args) {
    SysWork_StartDayAtTimeZero();
    return 1;
}

/* SetBgImm(variant, picture, part of the day): as SetBg, without a fade. */
#include "../game/ov000_story.h"

int Ov000_CmdSetBgImm(int *args) {
    int partOfDay = args[2];
    int variant = args[0];

    if (args[1] == -1) {
        Ov000_CmdSetBg(args);
    } else {
        if (partOfDay == -1) {
            partOfDay = SysWork_GetPartOfDay();
        }
        if (args[0] == -1) {
            variant = 1;
        }
        Ov000_SetBackground(variant, args[1], partOfDay);
    }
    return 1;
}

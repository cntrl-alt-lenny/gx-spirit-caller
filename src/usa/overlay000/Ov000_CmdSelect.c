/* Select(size, heading, choices): a menu with 2 + size choices. */
#include "../game/ov000_story.h"

int Ov000_CmdSelect(int *args) {
    char *heading = Ov000_FillInNames(Ov000_GetScriptText(args[1]));
    char *choices = Ov000_FillInNames(Ov000_GetScriptText(args[2]));

    Ov000_OpenMenu(args[0], heading, choices, data_ov000_021c8bac.state.menuBack);
    return 1;
}

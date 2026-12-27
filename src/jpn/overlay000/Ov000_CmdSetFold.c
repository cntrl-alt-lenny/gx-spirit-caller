/* SetFold(value): it goes to Sleep_SetDisabled; probably what the console does when it is closed. */
#include "../game/ov000_story.h"

extern void Sleep_SetDisabled(int disabled);

int Ov000_CmdSetFold(int *args) {
    Sleep_SetDisabled(args[0]);
    return 1;
}

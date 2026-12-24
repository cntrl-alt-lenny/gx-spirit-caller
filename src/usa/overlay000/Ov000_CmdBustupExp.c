/* BustupExp(portrait, expression) */
#include "../game/ov000_story.h"

int Ov000_CmdBustupExp(int *args) {
    Ov000_SetExpression(&gOv000_Portraits[args[0]], args[1]);
    return 1;
}

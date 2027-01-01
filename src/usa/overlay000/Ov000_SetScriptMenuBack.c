/* Can the menus of the scripts be left without a choice? BACK_..., as for Ov000_OpenMenu. */
#include "../game/ov000_story.h"

void Ov000_SetScriptMenuBack(u32 back) {
    gOv000_Script_StateBase.state.menuBack = back;
}

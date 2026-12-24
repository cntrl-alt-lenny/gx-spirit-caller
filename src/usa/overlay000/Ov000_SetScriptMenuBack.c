/* Can the menus of the scripts be left without a choice? BACK_..., as for Ov000_OpenMenu. */
#include "../game/ov000_story.h"

void Ov000_SetScriptMenuBack(u32 back) {
    data_ov000_021c8bac.state.menuBack = back;
}

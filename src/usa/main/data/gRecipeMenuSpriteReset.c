#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

/* SET falls through into data_020fbf0c at the next word. */
u32 gRecipeMenuSpriteReset[] = { SC_SET(SCRIPT_SHARED_VALUES + 1, 0) };

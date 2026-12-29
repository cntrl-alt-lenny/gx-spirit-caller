#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

u32 gEffectE0029ModelCommands2[] = {
    SC_SET(SCRIPT_SHARED_VALUES + 2, 1),
    SC_JUMP(gEffectE0029HonooSetupCommands),
};

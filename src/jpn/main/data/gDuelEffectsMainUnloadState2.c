#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gDuelEffectsMainUnloadState2[4] = {
    SC_UNLOAD_MODEL,
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 2),
    SC_RETURN,
};

#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gDuelEffectsMainScaleAndShow_Hide[4] = {
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_RETURN,
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_RETURN,
};

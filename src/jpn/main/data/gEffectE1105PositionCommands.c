#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE1105PositionCommands[13] = {
    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 24),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 24),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};

#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE1112Wait48[6] = {
    SC_WAIT(OPERAND_NUMBER, 48),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 42),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
    SC_STOP,
};

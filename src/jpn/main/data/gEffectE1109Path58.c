#include "../../game/script_commands.h"
#include "../../game/script_fragments.h"

u32 gEffectE1109Path58[5] = {
    SC_FILE_PATH(OPERAND_NUMBER, 58),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_STOP,
};

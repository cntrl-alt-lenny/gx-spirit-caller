#include "../../game/script_commands.h"
#include "../../game/script_jumps.h"

/* Both paths in gAttackReflectionModelCommands continue here. */
u32 gAttackReflectionFinishCommands[] = {
    SC_WAIT(OPERAND_NUMBER, 40),
    SC_UNLOAD_MODEL,
    SC_REQUEST(OPERAND_NUMBER, 0),
    SC_STOP,
    0, 0, /* Unexplained words after STOP. */
};

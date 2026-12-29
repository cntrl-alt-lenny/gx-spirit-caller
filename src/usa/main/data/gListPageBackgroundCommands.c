#include "../../game/script_commands.h"

extern int gListPageBackgroundReset;
extern u32 gListPageSelectBackground[];

u32 gListPageBackgroundCommands[10] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_BG_LAYER(OPERAND_NUMBER, 4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 32, 0x800, 0, gListPageBackgroundReset),
    SC_CALL(gListPageSelectBackground),
    SC_JUMP(gListPageBackgroundReset),
};

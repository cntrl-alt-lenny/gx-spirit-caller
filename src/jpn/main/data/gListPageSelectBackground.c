#include "../../game/list_scripts.h"
#include "../../game/script_commands.h"

u32 gListPageSelectBackground[24] = {
    SC_UNLOAD_BACKGROUND,
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 0, 0, gListPageBackgroundBase0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 1, 0, gListPageBackgroundBase8),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 2, 0, gListPageBackgroundBase12),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 3, 0, gListPageBackgroundBase0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 4, 0, gListPageBackgroundBase14),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 5, 0, gListPageBackgroundBase18),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 2, 6, 0, gListPageBackgroundBase22),
    SC_JUMP(gListPageBackgroundBase14),
};

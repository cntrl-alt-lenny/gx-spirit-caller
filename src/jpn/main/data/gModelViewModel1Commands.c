#include "../../game/script_commands.h"

extern u32 gModelViewModel1SelectActivateG[];
extern u32 gModelViewModel1SelectActivateF[];
extern u32 gModelViewModel1SelectActivateI[];
extern u32 gModelViewModel1SelectActivateS[];
extern u32 data_020fd8ac[];

u32 gModelViewModel1Commands[15] = {
    SC_SET(47, 4),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 2, 0, gModelViewModel1SelectActivateG),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 3, 0, gModelViewModel1SelectActivateF),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 4, 0, gModelViewModel1SelectActivateI),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 4, 5, 0, gModelViewModel1SelectActivateS),
    SC_JUMP(data_020fd8ac),
};

#include "game/script_commands.h"
#include "game/script_jumps.h"

extern u32 data_020fc070[];
extern u32 data_020fc0e8[];

u32 data_020fbf7c[27] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, data_020fbfe8),
    SC_COPY(38, 35),
    SC_COPY(39, 36),
    SC_JUMP_IF(OPERAND_NUMBER, SC_GT, 34, 4, 0, data_020fbf7c[12]),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 38, 240),
    SC_JUMP(data_020fbf7c[16]),

    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 38, -240),
    SC_JUMP(data_020fbf7c[16]),

    SC_CALL(data_020fc070),
    SC_CALL(data_020fc0e8),
    SC_SPRITE_POSITION(OPERAND_VALUE, 38, 39),
    SC_WAIT(OPERAND_VALUE, 46),
    SC_MOVE_SPRITE(OPERAND_VALUE, SC_BLOCK, 20, 35, 36, 0),
};

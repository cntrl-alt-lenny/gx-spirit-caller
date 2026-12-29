#include "../../game/script_commands.h"

extern ScriptModelData gMonplaneModels[];
extern int gModelViewModel0Return;
extern u32 gModelViewModel0Position[];
extern u32 gModelViewModel0AnimationUpdate[];

u32 gModelViewModel0Commands[87] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gModelViewModel0Commands),
    SC_COPY(8, 42),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 8, 8),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 8, 256),
    SC_LOAD_MODEL(OPERAND_VALUE, 47, gMonplaneModels),
    SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 8, 8, 8),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_CALL(gModelViewModel0Position),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xffbf),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfdff),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 46, 0xc, 0, gModelViewModel0Commands[33]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, gModelViewModel0Commands[37]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 46, 0x1, 0, gModelViewModel0Commands[37]),

    SC_CALL(gModelViewModel0AnimationUpdate),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfbff),

    SC_SET(52, 0),
    SC_CALL(gModelViewModel0Commands[42]),
    SC_JUMP(gModelViewModel0Commands),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gModelViewModel0Commands[73]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x200, 0, gModelViewModel0Commands[53]),
    SC_UNLOAD_MODEL,
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfdff),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_RETURN,

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x400, 0, gModelViewModel0Commands[66]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 46, 0xc, 0, gModelViewModel0Commands[62]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 46, 0x1, 0, gModelViewModel0Commands[66]),

    SC_CALL(gModelViewModel0AnimationUpdate),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfbff),

    SC_CALL(gModelViewModel0Position),
    SC_CALL(gModelViewModel0Commands[76]),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gModelViewModel0Commands[42]),

    SC_UNLOAD_MODEL,
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_RETURN,

    SC_JUMP_IF(OPERAND_NUMBER, SC_LT, 52, 3, 0, gModelViewModel0Commands[82]),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_JUMP(gModelViewModel0Return),

    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 52, 1),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_JUMP(gModelViewModel0Return),
};

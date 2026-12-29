#include "../../game/script_tables.h"
#include "../../game/list_scripts.h"
#include "../../game/script_commands.h"

u32 gListPagePictureInit[21] = {
    SC_SET(33, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8, 0, gListPagePictureInit[9]),
    SC_COPY(33, 32),
    SC_CALCULATE(OPERAND_NUMBER, SC_XOR, 33, 0x20),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 33, 0x20),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x200, 0, gListPagePictureUpdate),
    SC_CALL(gListPagePictureFilePath),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfdff),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x200),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
};

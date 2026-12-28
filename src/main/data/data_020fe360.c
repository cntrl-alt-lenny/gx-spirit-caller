#include "game/script_commands.h"

extern int data_020fe380;

u32 data_020fe360[8] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x1),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 1),
    SC_CALL(data_020fe380),
    SC_SHOW_SPRITE(OPERAND_NUMBER, 0),
    SC_JUMP(data_020fe360),
};

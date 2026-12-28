#include "game/script_commands.h"
#include "game/script_jumps.h"

extern u32 data_020c7a4c[];
extern u32 data_020c7a78[];
extern u32 data_020c7aa4[];

u32 data_020c7a0c[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 1, 0, data_020c7a4c),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 2, 0, data_020c7a0c[8]),
    SC_CALL(data_020c7a78),

    /* data_020c7a2c */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 4, 0, data_020c7a40),
    SC_CALL(data_020c7aa4),
};

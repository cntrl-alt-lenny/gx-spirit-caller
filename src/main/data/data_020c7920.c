#include "game/script_commands.h"
#include "game/script_jumps.h"

extern u32 data_020c7960[];
extern u32 data_020c79b4[];
extern u32 data_020c79dc[];

u32 data_020c7920[] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 0, 1, 0, data_020c7960),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 2, 0, data_020c7920[8]),
    SC_CALL(data_020c79b4),

    /* data_020c7940 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 0, 4, 0, data_020c7954),
    SC_CALL(data_020c79dc),
};

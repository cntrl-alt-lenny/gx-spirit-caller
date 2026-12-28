#include "game/script_commands.h"

/* Once bit 1 is set, execution continues at data_020fd618. */
u32 data_020fd604[5] = {
    SC_SET_WINDOW(OPERAND_NUMBER, 0, 0, 256, 192),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 0, 0x2),
};

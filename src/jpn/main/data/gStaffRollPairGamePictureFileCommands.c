#include "../../game/script_commands.h"

u32 gStaffRollPairGamePictureFileCommands[] = {
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),

    /* data_020c77e8 */
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 256),
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -257),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gStaffRollPairGamePictureFileCommands[2]),
    0, 0,
};

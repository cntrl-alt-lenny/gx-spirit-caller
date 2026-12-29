#include "../../game/script_commands.h"

extern u32 data_020fd99c[];

u32 gPackInfoDetailBasePRetry[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fd99c),
};

#include "../../game/script_commands.h"

extern u32 data_020fb79c[];

u32 gOv006_CardInfoModel0MaterialWait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fb79c),
};

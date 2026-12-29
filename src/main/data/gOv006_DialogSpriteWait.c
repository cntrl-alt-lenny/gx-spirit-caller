#include "game/script_commands.h"

extern u32 data_020fbdc4[];

u32 gOv006_DialogSpriteWait[] = {
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(data_020fbdc4),
};

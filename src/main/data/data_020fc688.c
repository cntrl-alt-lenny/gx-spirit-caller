#include "game/script_commands.h"

extern unsigned char data_020fc6a4[];

u32 data_020fc688[7] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4, 0, data_020fc6a4),
    SC_SPRITE_OFFSETS(SCRIPT_KEEP, 512),
    SC_RETURN,
};

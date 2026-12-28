#include "game/script_commands.h"

extern unsigned char data_020e3788[];

u32 data_020e376c[] = {
    SC_CALL(data_020e3788),
    SC_RETURN,
};

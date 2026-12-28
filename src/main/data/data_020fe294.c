#include "game/script_commands.h"

extern u32 data_020fe2d8[];
extern u32 data_020fe2e4[];
extern u32 data_020fe2f0[];
extern u32 data_020fe2fc[];
extern u32 data_020fe308[];
extern u32 data_020fe314[];
extern u32 data_020fe320[];
extern u32 data_020fe32c[];
extern u32 data_020fe338[];
extern u32 data_020fe344[];
extern u32 data_020fe360[];

u32 data_020fe294[17] = {
    SC_SCREEN(OPERAND_NUMBER, 1),
    SC_CALL(data_020fe294[5]),
    SC_JUMP(data_020fe360),

    SC_SET(46, 16),
    SC_BRANCH(SC_BRANCH_JUMP, 5, 10),
        SC_ADDRESS(data_020fe2d8), SC_ADDRESS(data_020fe2e4),
        SC_ADDRESS(data_020fe2f0), SC_ADDRESS(data_020fe2fc), SC_ADDRESS(data_020fe308),
        SC_ADDRESS(data_020fe314), SC_ADDRESS(data_020fe320), SC_ADDRESS(data_020fe32c),
        SC_ADDRESS(data_020fe338), SC_ADDRESS(data_020fe344),
};

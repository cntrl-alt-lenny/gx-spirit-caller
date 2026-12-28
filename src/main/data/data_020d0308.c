#include "game/script_assets.h"
#include "game/script_commands.h"

extern int data_020d0340;
extern u32 data_020d0344[];

u32 data_020d0308[] = {
    SC_CALL(data_020d0344),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 48, 2, 0, data_020d0340),
    SC_JUMP(data_020d0308[7]),

    /* data_020d0324 */
    SC_SET_MESH(OPERAND_NUMBER, 8, data_020cdd30.entries),
    SC_FILE_PATH(OPERAND_NUMBER, 58),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_UNLOAD_MODEL,
    SC_STOP,
};

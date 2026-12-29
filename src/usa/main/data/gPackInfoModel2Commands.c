#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

u32 gPackInfoModel2Commands[18] = {
    SC_SET_MESH_AT(OPERAND_NUMBER, 0, gPackInfoMesh.entries, 0x17000, 0),
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),

    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_BITS_SET, 32, 0x200),
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfdff),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gPackInfoModel2Commands[6]),
    0, 0, 0, 0, /* Unexplained trailing words. */
};

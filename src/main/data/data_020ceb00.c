#include "game/script_assets.h"
#include "game/script_commands.h"

u32 data_020ceb00[] = {
    SC_COPY(48, 35),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 0, 0, data_020ceb00[7]),
    SC_SET(34, 56),
    SC_JUMP(data_020ceb00[14]),

    /* data_020ceb1c */
    SC_SET(34, 57),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 48, -1),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 360),
    SC_JUMP(data_020ceb00[14]),

    /* data_020ceb38 */
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 48, 72),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 48, 2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 0, 0, data_020ceb00[50]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 1, 0, data_020ceb00[56]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 2, 0, data_020ceb00[62]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 3, 0, data_020ceb00[68]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 4, 0, data_020ceb00[74]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 5, 0, data_020ceb00[80]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 6, 0, data_020ceb00[86]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 7, 0, data_020ceb00[92]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 8, 0, data_020ceb00[98]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 48, 9, 0, data_020ceb00[104]),
    SC_JUMP(data_020ceb00[50]),

    /* data_020cebc8 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x2e000, 0x0),
    SC_JUMP(data_020ceb00[110]),

    /* data_020cebe0 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x2e400, 0x0),
    SC_JUMP(data_020ceb00[110]),

    /* data_020cebf8 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x2e800, 0x0),
    SC_JUMP(data_020ceb00[110]),

    /* data_020cec10 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x2ec00, 0x0),
    SC_JUMP(data_020ceb00[110]),

    /* data_020cec28 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x2f000, 0x0),
    SC_JUMP(data_020ceb00[110]),

    /* data_020cec40 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x31c00, 0x0),
    SC_JUMP(data_020ceb00[110]),

    /* data_020cec58 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x32000, 0x0),
    SC_JUMP(data_020ceb00[110]),

    /* data_020cec70 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x32400, 0x0),
    SC_JUMP(data_020ceb00[110]),

    /* data_020cec88 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x32800, 0x0),
    SC_JUMP(data_020ceb00[110]),

    /* data_020ceca0 */
    SC_SET_MESH_AT(OPERAND_NUMBER, 3, data_020cdd30.entries, 0x32c00, 0x0),
    SC_JUMP(data_020ceb00[110]),

    /* data_020cecb8 */
    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_RETURN,
};

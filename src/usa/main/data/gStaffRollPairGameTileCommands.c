#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern u32 gStaffRollPairGameUpdateLoopCommands[];
extern u32 gStaffRollPairGameTileEntryCommands[];

u32 gStaffRollPairGameTileCommands[] = {
    SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, -128, 0),
    SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
    SC_DESCRIBE_TEXTURE(OPERAND_NUMBER, 1, gStaffRollPairGameMeshes.entries),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gStaffRollPairGameTileCommands[23]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 1, 0, gStaffRollPairGameTileCommands[29]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 2, 0, gStaffRollPairGameTileCommands[35]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 3, 0, gStaffRollPairGameTileCommands[41]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 4, 0, gStaffRollPairGameTileCommands[47]),

    /* data_020c75a4 */
    SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x14000),
    SC_SET_PALETTE(OPERAND_NUMBER, 1, 0xa200),
    SC_JUMP(gStaffRollPairGameTileCommands[53]),

    /* data_020c75bc */
    SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x13000),
    SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x8d00),
    SC_JUMP(gStaffRollPairGameTileCommands[53]),

    /* data_020c75d4 */
    SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x12000),
    SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x7800),
    SC_JUMP(gStaffRollPairGameTileCommands[53]),

    /* data_020c75ec */
    SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x11000),
    SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x6300),
    SC_JUMP(gStaffRollPairGameTileCommands[53]),

    /* data_020c7604 */
    SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x10000),
    SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x4e00),
    SC_JUMP(gStaffRollPairGameTileCommands[53]),

    /* data_020c761c */
    SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x15000),
    SC_SET_PALETTE(OPERAND_NUMBER, 0, 0xb700),
    SC_JUMP(gStaffRollPairGameTileCommands[59]),

    /* data_020c7634 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 4, 0, gStaffRollPairGameUpdateLoopCommands),
    SC_CALL(gStaffRollPairGameTileEntryCommands),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, -5),
};

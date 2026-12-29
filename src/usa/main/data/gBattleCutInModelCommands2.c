#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern unsigned char gBattleCutInModel2PaletteBrightnessCommands[];
extern u32 gBattleCutInModel2ExitCommands[];
extern int gBattleCutInModel2StopCommands;
extern ScriptModelData gMonplaneModels[];
extern ScriptModelData gMonplaneGuardModels[];

u32 gBattleCutInModelCommands2[] = {
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 2, 2),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 18, 1, 0, gBattleCutInModel2StopCommands),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 2),
    SC_LOAD_MODEL(OPERAND_VALUE, 46, gMonplaneModels),
    SC_MOVE_TEXTURE(OPERAND_NUMBER, 0, 0, 0xe000),
    SC_MOVE_PALETTE(OPERAND_NUMBER, 0, 0, 0xc000),
    SC_COPY(50, 35),
    SC_COPY(51, 36),
    SC_COPY(52, 37),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 19, 0, 0, gBattleCutInModelCommands2[25]),
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 50, 64),
    SC_JUMP(gBattleCutInModelCommands2[29]),

    /* data_020cd688 */
    SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 50, -64),
    SC_JUMP(gBattleCutInModelCommands2[29]),

    /* data_020cd698 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 16, 0, gBattleCutInModelCommands2[57]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 1, 0, gBattleCutInModelCommands2[57]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 16, 0, gBattleCutInModelCommands2[44]),
    SC_UNLOAD_ANIMATION(-1, ANIMATE_NODES),
    SC_LOAD_ANIMATION(OPERAND_VALUE, 47, 0, ANIMATE_NODES | ANIMATE_MATRICES, gMonplaneGuardModels),
    SC_JUMP(gBattleCutInModelCommands2[49]),

    /* data_020cd6d4 */
    SC_LOAD_ANIMATION(OPERAND_VALUE, 47, 0, ANIMATE_MATRICES, gMonplaneGuardModels),
    SC_JUMP(gBattleCutInModelCommands2[49]),

    /* data_020cd6e8 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 8, 0, gBattleCutInModelCommands2[65]),
    SC_LOAD_ANIMATION(OPERAND_NUMBER, 0, 1, ANIMATE_KEEP | ANIMATE_NODES, gMonplaneFloatAnimation.model),
    SC_JUMP(gBattleCutInModelCommands2[65]),

    /* data_020cd708 */
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 4, 0, gBattleCutInModelCommands2[65]),
    SC_LOAD_ANIMATION(OPERAND_NUMBER, 0, 1, ANIMATE_KEEP | ANIMATE_NODES, gMonplaneFloatAnimation.model),
    SC_JUMP(gBattleCutInModelCommands2[65]),

    /* data_020cd728 */
    SC_COPY(24, 42),
    SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 24, 8),
    SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 24, 256),
    SC_SET_POSITION(OPERAND_VALUE, 50, 51, 52),
    SC_MOVE(OPERAND_VALUE, SC_ASYNC, 21, 35, 36, 37),
    SC_SCALE(OPERAND_VALUE, SC_BLOCK, 0, 24, 24, 24),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 3, 3),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 18, 16, 0, gBattleCutInModel2ExitCommands),
    SC_WAIT(OPERAND_NUMBER, 27),
    SC_SHAKE(OPERAND_NUMBER, SC_ASYNC, 15, -4, 4, 0),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 18, 64, 0, gBattleCutInModel2PaletteBrightnessCommands),
    SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
    SC_PALETTE_BRIGHTNESS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 16),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_PALETTE_BRIGHTNESS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 12),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_PALETTE_BRIGHTNESS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 8),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_PALETTE_BRIGHTNESS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 4),
    SC_WAIT(OPERAND_NUMBER, 3),
    SC_PALETTE_BRIGHTNESS(OPERAND_NUMBER, OPERAND_NUMBER, 0, 0),
    SC_WAIT(OPERAND_NUMBER, 42),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
    SC_FADE(OPERAND_NUMBER, SC_BLOCK, 30, 0, 0, 0),
    SC_UNLOAD_MODEL,
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 2),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_EQ, 2, 3),
    SC_WAIT_UNTIL(OPERAND_NUMBER, SC_NE, 2, 3),
    SC_JUMP(gBattleCutInModel2StopCommands),
};

#include "../../game/script_assets.h"
#include "../../game/script_commands.h"

extern int gDuelEffectSubDetailAnimation_Return;
extern ScriptModelData gMonplaneModels[];
extern ScriptModelData gMonplaneGuardModels[];

u32 gDuelEffectSubDetailAnimation[66] = {
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x10, 0, gDuelEffectSubDetailAnimation[38]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 0x1, 0, gDuelEffectSubDetailAnimation[25]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 0x10, 0, gDuelEffectSubDetailAnimation[16]),
    SC_UNLOAD_ANIMATION(1, ANIMATE_NODES),
    SC_UNLOAD_ANIMATION(-1, ANIMATE_NODES),
    SC_LOAD_ANIMATION(OPERAND_VALUE, 47, 0, ANIMATE_NODES | ANIMATE_MATRICES, gMonplaneGuardModels),
    SC_JUMP(gDuelEffectSubDetailAnimation[25]),

    SC_UNLOAD_ANIMATION(1, ANIMATE_NODES),
    SC_LOAD_ANIMATION(OPERAND_NUMBER, 46, -1, ANIMATE_NODES, gMonplaneModels),
    SC_LOAD_ANIMATION(OPERAND_VALUE, 47, 0, ANIMATE_MATRICES, gMonplaneGuardModels),
    SC_JUMP(gDuelEffectSubDetailAnimation[25]),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 0xc, 0, gDuelEffectSubDetailAnimation_Return),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 0x8, 0, gDuelEffectSubDetailAnimation[33]),
    SC_JUMP(gDuelEffectSubDetailAnimation_Return),

    SC_LOAD_ANIMATION(OPERAND_NUMBER, 0, 1, ANIMATE_KEEP | ANIMATE_NODES, gMonplaneFloatAnimation.model),
    SC_JUMP(gDuelEffectSubDetailAnimation_Return),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 0x10, 0, gDuelEffectSubDetailAnimation[47]),
    SC_UNLOAD_ANIMATION(1, ANIMATE_NODES),
    SC_LOAD_ANIMATION(OPERAND_VALUE, 46, -1, ANIMATE_NODES | ANIMATE_MATRICES, gMonplaneModels),
    SC_JUMP(gDuelEffectSubDetailAnimation[53]),

    SC_UNLOAD_ANIMATION(1, ANIMATE_NODES),
    SC_LOAD_ANIMATION(OPERAND_VALUE, 46, -1, ANIMATE_NODES | ANIMATE_MATRICES, gMonplaneModels),
    SC_JUMP(gDuelEffectSubDetailAnimation[53]),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 45, 0xc, 0, gDuelEffectSubDetailAnimation_Return),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_SET, 45, 0x4, 0, gDuelEffectSubDetailAnimation[61]),
    SC_JUMP(gDuelEffectSubDetailAnimation_Return),

    SC_LOAD_ANIMATION(OPERAND_NUMBER, 0, 1, ANIMATE_KEEP | ANIMATE_NODES, gMonplaneFloatAnimation.model),
    SC_JUMP(gDuelEffectSubDetailAnimation_Return),
};

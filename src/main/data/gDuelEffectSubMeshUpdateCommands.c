#include "game/script_commands.h"

extern ScriptMeshData gDuelEffectSubMeshes[];
extern unsigned char gDuelEffectSubMeshFade[];

u32 gDuelEffectSubMeshUpdateCommands[70] = {
    SC_SET(33, 0),
    SC_CALL(gDuelEffectSubMeshUpdateCommands[66]),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_BILLBOARD(OPERAND_NUMBER, 1),
    SC_ID(OPERAND_NUMBER, 2, 5),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1, 0, gDuelEffectSubMeshUpdateCommands[32]),
    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x100, 0, gDuelEffectSubMeshUpdateCommands[19]),
    SC_CALL(gDuelEffectSubMeshUpdateCommands[34]),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xfeff),
    SC_CALCULATE(OPERAND_NUMBER, SC_OR, 33, 0x100),

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x1000, 0, gDuelEffectSubMeshUpdateCommands[26]),
    SC_CALL(gDuelEffectSubMeshUpdateCommands[37]),
    SC_CALCULATE(OPERAND_NUMBER, SC_AND, 32, 0xefff),

    SC_CALL(gDuelEffectSubMeshFade),
    SC_SET(32, 0),
    SC_WAIT(OPERAND_NUMBER, 1),
    SC_JUMP(gDuelEffectSubMeshUpdateCommands[7]),

    SC_UNLOAD_MODEL,
    SC_RETURN,

    SC_FILE_PATH(OPERAND_VALUE, 34),
    SC_SHOW_MODEL(OPERAND_NUMBER, 1),
    SC_RETURN,

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x2000, 0, gDuelEffectSubMeshUpdateCommands[45]),
    SC_SET_VERTICES(OPERAND_NUMBER, 1, gDuelEffectSubMeshes),
    SC_SET_TEX_COORDS(OPERAND_NUMBER, 1, gDuelEffectSubMeshes),
    SC_RETURN,

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x4000, 0, gDuelEffectSubMeshUpdateCommands[53]),
    SC_SET_VERTICES(OPERAND_NUMBER, 2, gDuelEffectSubMeshes),
    SC_SET_TEX_COORDS(OPERAND_NUMBER, 2, gDuelEffectSubMeshes),
    SC_RETURN,

    SC_JUMP_IF(OPERAND_NUMBER, SC_BITS_CLEAR, 32, 0x8000, 0, gDuelEffectSubMeshUpdateCommands[61]),
    SC_SET_VERTICES(OPERAND_NUMBER, 3, gDuelEffectSubMeshes),
    SC_SET_TEX_COORDS(OPERAND_NUMBER, 3, gDuelEffectSubMeshes),
    SC_RETURN,

    SC_SET_VERTICES(OPERAND_NUMBER, 0, gDuelEffectSubMeshes),
    SC_SET_TEX_COORDS(OPERAND_NUMBER, 0, gDuelEffectSubMeshes),
    SC_RETURN,

    SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
    SC_RETURN,
};

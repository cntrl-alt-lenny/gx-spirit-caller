#include "game/script_assets.h"
#include "game/script_commands.h"

extern unsigned char gEffectE1109Path58[];
extern u32 gEffectE1109Mesh12Then8[];
extern unsigned char gEffectE1109SplitFlags[];

u32 gEffectE1109Mesh8Commands[] = {
    SC_CALL(gEffectE1109SplitFlags),
    SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 34, 0, 0, gEffectE1109Mesh12Then8),
    SC_SET_MESH(OPERAND_NUMBER, 8, gDuelEffectsMeshes.entries),
    SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE1109Path58),
    SC_FILE_PATH(OPERAND_NUMBER, 59),
    SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    SC_WAIT(OPERAND_NUMBER, 105),
};

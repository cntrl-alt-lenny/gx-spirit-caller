#include "game/script_assets.h"
#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[4];
    u32 end;
    u32 commands0[15];
    u32 commands1[46];
    u32 commands2[7];
    u32 commands3[10];
} data_020d30a0 = {
    SCRIPT_BEGIN,
    {
        { data_020d30a0.commands0, OBJECT_3D },
        { data_020d30a0.commands1, OBJECT_3D },
        { data_020d30a0.commands2, OBJECT_3D },
        { data_020d30a0.commands3, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 50),
        SC_LOAD_MODEL(OPERAND_NUMBER, 105, data_020dcfc0),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 154, 237),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 12, 12, 12),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_WAIT(OPERAND_NUMBER, 40),
        SC_UNLOAD_MODEL,
        SC_WAIT(OPERAND_NUMBER, 30),
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 2, data_020dcfc0),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 153, 236),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 0, -128, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 10, 10, 10),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x0),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x16000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x1500),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 15, 31, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 6),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 24, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 15, 0, 0, 0),
        SC_STOP,
    },
    {
        SC_SET_MESH(OPERAND_NUMBER, 8, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 58),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_SET_MESH(OPERAND_NUMBER, 9, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 59),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_UNLOAD_MODEL,
        SC_STOP,
        0, 0, 0,
    },
};

#include "game/script_assets.h"
#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[46];
    u32 commands1[7];
    u32 commands2[11];
} data_020d36c0 = {
    SCRIPT_BEGIN,
    {
        { data_020d36c0.commands0, OBJECT_3D },
        { data_020d36c0.commands1, OBJECT_3D },
        { data_020d36c0.commands2, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 107, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 40),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0x0),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x16000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x1500),
        SC_ALPHA_SCALE(OPERAND_NUMBER, OPERAND_NUMBER, -1, 0),
        SC_ALPHA_SCALE(OPERAND_NUMBER, OPERAND_NUMBER, 2, 1),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 20, 0, 0),
        SC_HIDE_WHILE_BUSY(OPERAND_NUMBER, 1, 1),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 6),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 54),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET_MESH(OPERAND_NUMBER, 8, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 58),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT_LOAD,
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_SET_MESH(OPERAND_NUMBER, 9, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 59),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT_LOAD,
        SC_UNLOAD_MODEL,
        SC_STOP,
        0, 0, 0, 0,
    },
};

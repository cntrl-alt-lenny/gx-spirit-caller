#include "game/script_assets.h"
#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[3];
    u32 end;
    u32 commands0[51];
    u32 commands1[8];
    u32 commands2[9];
} data_020d4750 = {
    SCRIPT_BEGIN,
    {
        { data_020d4750.commands0, OBJECT_3D },
        { data_020d4750.commands1, OBJECT_3D },
        { data_020d4750.commands2, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 1, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 126, data_020dcfc0),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 197, 73),
        SC_BILLBOARD(OPERAND_NUMBER, 1),
        SC_DEPTH_UPDATE(OPERAND_NUMBER, 1),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 8, 8, 8),
        SC_SET_TEXTURE(OPERAND_NUMBER, 1, 0x14000),
        SC_SET_PALETTE(OPERAND_NUMBER, 1, 0xd600),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x13000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0xc100),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 60, 0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 60, 0),
        SC_FADE(OPERAND_NUMBER, SC_BLOCK, 0, 31, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 12),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 30, 0),
        SC_WAIT(OPERAND_NUMBER, 42),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 72, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_SCALE(OPERAND_NUMBER, SC_ASYNC, 20, 16, 16, 16),
        SC_FADE(OPERAND_NUMBER, SC_ASYNC, 20, 0, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 20),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_WAIT(OPERAND_NUMBER, 1),
        SC_SET_MESH(OPERAND_NUMBER, 12, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 61),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_WAIT(OPERAND_NUMBER, 2),
        SC_SET_MESH(OPERAND_NUMBER, 13, data_020cdd30.entries),
        SC_FILE_PATH(OPERAND_NUMBER, 62),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_WAIT(OPERAND_NUMBER, 3),
        SC_UNLOAD_MODEL,
        SC_STOP,
        0,
    },
};

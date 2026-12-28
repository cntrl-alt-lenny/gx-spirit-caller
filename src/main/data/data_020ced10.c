#include "game/script_assets.h"
#include "game/script_commands.h"

extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[5];
    u32 end;
    u32 commands0[19];
    u32 commands1[26];
    u32 commands2[26];
    u32 commands3[7];
    u32 commands4[10];
} data_020ced10 = {
    SCRIPT_BEGIN,
    {
        { data_020ced10.commands0, OBJECT_3D },
        { data_020ced10.commands1, OBJECT_3D },
        { data_020ced10.commands2, OBJECT_3D },
        { data_020ced10.commands3, OBJECT_3D },
        { data_020ced10.commands4, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 5, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 40),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 8, 8, 8),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 20, 0),
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_UNLOAD_MODEL,
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 6, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 40),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x17000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 45, 0),
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_UNLOAD_MODEL,
        SC_STOP,
    },
    {
        SC_SKIP_TEXTURE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_SKIP_PALETTE(OPERAND_NUMBER, OPERAND_NUMBER, 0, 1),
        SC_LOAD_MODEL(OPERAND_NUMBER, 7, data_020dcfc0),
        SC_CALCULATE(OPERAND_NUMBER, SC_ADD, 36, 40),
        SC_SET_POSITION(OPERAND_VALUE, 35, 36, 37),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_SET_TEXTURE(OPERAND_NUMBER, 0, 0x16000),
        SC_SET_PALETTE(OPERAND_NUMBER, 0, 0x1500),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 45, 0),
        SC_WAIT(OPERAND_NUMBER, 60),
        SC_UNLOAD_MODEL,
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

#include "game/script_commands.h"

extern int data_020cf1d4;
extern u32 data_020cf1d8[];
extern u32 data_020cf278[];
extern u32 data_020cf31c[];
extern u32 data_020cf3c0[];
extern u32 data_020cf47c[];
extern u32 data_020cf538[];
extern u32 data_020cf578[];
extern u32 data_020cf5d4[];
extern ScriptModelData data_020dcfc0[];

struct {
    u32 begin;
    ScriptPart parts[9];
    u32 end;
    u32 commands0[37];
} data_020cf0f0 = {
    SCRIPT_BEGIN,
    {
        { data_020cf0f0.commands0, OBJECT_3D },
        { data_020cf1d8, OBJECT_3D },
        { data_020cf278, OBJECT_3D },
        { data_020cf31c, OBJECT_3D },
        { data_020cf3c0, OBJECT_3D },
        { data_020cf47c, OBJECT_3D },
        { data_020cf538, OBJECT_3D },
        { data_020cf578, OBJECT_3D },
        { data_020cf5d4, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_LOAD_MODEL(OPERAND_NUMBER, 19, data_020dcfc0),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_COPY(48, 45),
        SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 48, 256),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 48, 1),
        SC_COPY(32, 48),
        SC_COPY(48, 45),
        SC_CALCULATE(OPERAND_NUMBER, SC_DIVIDE, 48, 4096),
        SC_CALCULATE(OPERAND_NUMBER, SC_AND, 48, 1),
        SC_JUMP_IF(OPERAND_VALUE, SC_NE, 48, 32, 0, data_020cf1d4),
        SC_WAIT(OPERAND_NUMBER, 155),
        SC_SHOW_MODEL(OPERAND_NUMBER, 1),
        SC_SET_POSITION(OPERAND_NUMBER, 0, 148, 224),
        SC_ROTATE(OPERAND_NUMBER, SC_BLOCK, 0, 39, 0, 0),
        SC_SCALE(OPERAND_NUMBER, SC_BLOCK, 0, 16, 16, 16),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 2, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 10),
        SC_ANIMATION_MODES(OPERAND_NUMBER, 0, 110, 0),
        SC_WAIT(OPERAND_NUMBER, 75),
        SC_SHOW_MODEL(OPERAND_NUMBER, 0),
    },
};

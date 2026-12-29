#include "game/sprite_scripts.h"
#include "game/script_commands.h"

extern unsigned char gEffectE0025BaseTransformCommands[];
extern int gEffectE0025BaseStopCommands;
extern u32 gEffectE0025ModelCommands5[];
extern u32 gEffectE0025ModelCommands6[];
extern u32 gEffectE0025ModelCommands7[];
extern u32 gEffectE0025ModelCommands8[];
extern u32 gEffectE0025ModelCommands9[];
extern u32 gEffectE0025ModelCommands10[];
extern u32 gEffectE0025ModelCommands11[];
extern u32 gEffectE0025ModelCommands12[];
extern u32 gEffectE0025ModelCommands13[];
extern u32 gEffectE0025ModelCommands14[];
extern u32 gEffectE0025GroupLayoutCommands[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020d13a0 gEffectE0025Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE0025Script.commands0, OBJECT_EFFECT },
        { gEffectE0025Script.commands2, OBJECT_3D },
        { gEffectE0025Script.commands3, OBJECT_3D },
        { gEffectE0025Script.commands4, OBJECT_3D },
        { gEffectE0025Script.commands5, OBJECT_3D },
        { gEffectE0025Script.commands6, OBJECT_3D },
        { gEffectE0025ModelCommands5, OBJECT_3D },
        { gEffectE0025ModelCommands6, OBJECT_3D },
        { gEffectE0025ModelCommands7, OBJECT_3D },
        { gEffectE0025ModelCommands8, OBJECT_3D },
        { gEffectE0025ModelCommands9, OBJECT_3D },
        { gEffectE0025ModelCommands10, OBJECT_3D },
        { gEffectE0025ModelCommands11, OBJECT_3D },
        { gEffectE0025ModelCommands12, OBJECT_3D },
        { gEffectE0025ModelCommands13, OBJECT_3D },
        { gEffectE0025ModelCommands14, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 180),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025Script.commands1),
        SC_WAIT(OPERAND_NUMBER, 45),
        SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 0, 0, 0, 0),
        SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 60, 16, 0, 0),
        SC_WAIT(OPERAND_NUMBER, 15),
        SC_FADE_BRIGHTNESS_EFFECT(OPERAND_NUMBER, SC_BLOCK, 30, 0, 0, 0),
    },
    {
        SC_REQUEST(OPERAND_NUMBER, SC_CLOSE),
        SC_STOP,
    },
    {
        SC_SET(34, 0),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE0025Script.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE0025Script.commands7),
        SC_JUMP(gEffectE0025BaseStopCommands),
    },
    {
        SC_SET(34, 1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, gEffectE0025Script.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE0025Script.commands7),
        SC_JUMP(gEffectE0025BaseStopCommands),
    },
    {
        SC_SET(34, 2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gEffectE0025Script.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE0025Script.commands7),
        SC_JUMP(gEffectE0025BaseStopCommands),
    },
    {
        SC_SET(34, 3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 3, 0, gEffectE0025Script.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE0025Script.commands7),
        SC_JUMP(gEffectE0025BaseStopCommands),
    },
    {
        SC_SET(34, 4),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 4, 0, gEffectE0025Script.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE0025Script.commands7),
        SC_JUMP(gEffectE0025BaseStopCommands),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025Script.commands8),
        SC_COPY(44, 34),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 15),
        SC_WAIT(OPERAND_VALUE, 44),
    },
    {
        SC_SET(35, 0),
        SC_SET(36, 122),
        SC_SET(37, 136),
        SC_SET(42, 12),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025Script.commands9),
        SC_CALL(gEffectE0025GroupLayoutCommands),
        SC_SET(42, 6),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gEffectE0025Script.commands10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025Script.commands10),
        SC_SET(46, 46),
        SC_LOAD_SHARED(OPERAND_VALUE, 46, gEffectModelData, 0, -1),
        SC_FLAG9(OPERAND_NUMBER, 1),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 4, 0),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 0),
        SC_JUMP(gEffectE0025BaseTransformCommands),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE0025Script.commands11),
        SC_SET(46, 46),
        SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
        SC_FLAG9(OPERAND_NUMBER, 1),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 4, 0),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 0),
        SC_JUMP(gEffectE0025BaseTransformCommands),
    },
    {
        SC_SET(46, 45),
        SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
        SC_JUMP(gEffectE0025BaseTransformCommands),
    },
};

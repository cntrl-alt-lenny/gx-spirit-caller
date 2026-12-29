#include "../../game/sprite_scripts.h"
#include "../../game/script_commands.h"

#include "../../game/script_fragments.h"
extern int gEffectE1125BaseStop;
extern u32 gEffectE1125Head0Commands[];
extern u32 gEffectE1125Head1Commands[];
extern u32 gEffectE1125Head2Commands[];
extern u32 gEffectE1125Head3Commands[];
extern u32 gEffectE1125Head4Commands[];
extern u32 gEffectE1125Letter0Commands[];
extern u32 gEffectE1125Letter1Commands[];
extern u32 gEffectE1125Letter2Commands[];
extern u32 gEffectE1125Letter3Commands[];
extern u32 gEffectE1125Letter4Commands[];
extern u32 gEffectE1125IndexOffset[];
extern ScriptModelData gEffectModelData[];

SpriteScript_020d13a0 gEffectE1125Script = {
    SCRIPT_BEGIN,
    {
        { gEffectE1125Script.commands0, OBJECT_EFFECT },
        { gEffectE1125Script.commands2, OBJECT_3D },
        { gEffectE1125Script.commands3, OBJECT_3D },
        { gEffectE1125Script.commands4, OBJECT_3D },
        { gEffectE1125Script.commands5, OBJECT_3D },
        { gEffectE1125Script.commands6, OBJECT_3D },
        { gEffectE1125Head0Commands, OBJECT_3D },
        { gEffectE1125Head1Commands, OBJECT_3D },
        { gEffectE1125Head2Commands, OBJECT_3D },
        { gEffectE1125Head3Commands, OBJECT_3D },
        { gEffectE1125Head4Commands, OBJECT_3D },
        { gEffectE1125Letter0Commands, OBJECT_3D },
        { gEffectE1125Letter1Commands, OBJECT_3D },
        { gEffectE1125Letter2Commands, OBJECT_3D },
        { gEffectE1125Letter3Commands, OBJECT_3D },
        { gEffectE1125Letter4Commands, OBJECT_3D },
    },
    SCRIPT_END,
    {
        SC_WAIT(OPERAND_NUMBER, 180),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125Script.commands1),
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
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 0, 0, gEffectE1125Script.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE1125Script.commands7),
        SC_JUMP(gEffectE1125BaseStop),
    },
    {
        SC_SET(34, 1),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 1, 0, gEffectE1125Script.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE1125Script.commands7),
        SC_JUMP(gEffectE1125BaseStop),
    },
    {
        SC_SET(34, 2),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 2, 0, gEffectE1125Script.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE1125Script.commands7),
        SC_JUMP(gEffectE1125BaseStop),
    },
    {
        SC_SET(34, 3),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 3, 0, gEffectE1125Script.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE1125Script.commands7),
        SC_JUMP(gEffectE1125BaseStop),
    },
    {
        SC_SET(34, 4),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 4, 0, gEffectE1125Script.commands7),
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 45, 5, 0, gEffectE1125Script.commands7),
        SC_JUMP(gEffectE1125BaseStop),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125Script.commands8),
        SC_COPY(44, 34),
        SC_CALCULATE(OPERAND_NUMBER, SC_MULTIPLY, 44, 15),
        SC_WAIT(OPERAND_VALUE, 44),
    },
    {
        SC_SET(35, 0),
        SC_SET(36, 122),
        SC_SET(37, 136),
        SC_SET(42, 12),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125Script.commands9),
        SC_CALL(gEffectE1125IndexOffset),
        SC_SET(42, 6),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_EQ, 34, 0, 0, gEffectE1125Script.commands10),
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125Script.commands10),
        SC_SET(46, 46),
        SC_LOAD_SHARED(OPERAND_VALUE, 46, gEffectModelData, 0, -1),
        SC_FLAG9(OPERAND_NUMBER, 1),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 4, 0),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 0),
        SC_JUMP(gEffectE1125BaseTransform),
    },
    {
        SC_JUMP_IF(OPERAND_NUMBER, SC_NE, 45, 5, 0, gEffectE1125Script.commands11),
        SC_SET(46, 46),
        SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
        SC_FLAG9(OPERAND_NUMBER, 1),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 4, 0),
        SC_SHOW_NODES(OPERAND_NUMBER, OPERAND_NUMBER, 5, 0),
        SC_JUMP(gEffectE1125BaseTransform),
    },
    {
        SC_SET(46, 45),
        SC_LOAD_MODEL(OPERAND_VALUE, 46, gEffectModelData),
        SC_JUMP(gEffectE1125BaseTransform),
    },
};

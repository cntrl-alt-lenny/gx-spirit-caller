/* game/effect_file_names.h: the file names of the duel's effects, scenes and result pictures, one
 * after another without padding. Used by gEffectModelData, gFMagicModelData, gDuelModelData and
 * gDuelResultModelData.
 *
 * Each .inc file lists the names of one table. A member has the length of its text, so the lists
 * give both the type and the data. One struct holds them all: the compiler would pad and reorder
 * separate arrays. The symbol is that of the first name.
 *
 * A member is called after its file, with the ending turned into the ScriptModelData field that
 * takes it: .narc.LZ Archive, _mdl Model, _mdlanm Nodes, _matanm Colour, _texanm Matrix,
 * _texptn Texture. An underscore stays only between two digits. */
#ifndef GAME_EFFECT_FILE_NAMES_H_
#define GAME_EFFECT_FILE_NAMES_H_

#define FILE_NAME(member, text) char member[sizeof(text)];
typedef struct {
    struct {
#include "game/effect_model_names.inc"
    } effects;
    struct {
#include "game/effect_magic_names.inc"
    } magic;
    struct {
#include "game/effect_scenes_names.inc"
    } scenes;
    struct {
#include "game/effect_results_names.inc"
    } results;
} EffectFileNames;                  /* 0x6556 bytes */
#undef FILE_NAME

extern EffectFileNames gPath_effect_e0000_narc;

#endif /* GAME_EFFECT_FILE_NAMES_H_ */

/* game/monster_file_names.h: the file names of the monster planes, one after another without
 * padding. Used by gMonplaneModels, gMonplaneGuardModels and gMonplaneFloatAnimation.
 *
 * Each .inc file lists the names of one table. A member has the length of its text, so the lists
 * give both the type and the data. One struct holds them all: the compiler would pad and reorder
 * separate arrays. The symbol is that of the first name.
 *
 * A member is called after its file, with the ending turned into the ScriptModelData field that
 * takes it: .narc.LZ Archive, _mdl Model, _mdlanm Nodes, _matanm Colour, _texanm Matrix,
 * _visanm Visibility. */
#ifndef GAME_MONSTER_FILE_NAMES_H_
#define GAME_MONSTER_FILE_NAMES_H_

#define FILE_NAME(member, text) char member[sizeof(text)];
typedef struct {
    struct {
#include "game/monster_planes_names.inc"
    } planes;
    struct {
#include "game/monster_guards_names.inc"
    } guards;
    struct {
#include "game/monster_float_names.inc"
    } floating;
} MonsterFileNames;                 /* 0xa826 bytes */
#undef FILE_NAME

extern MonsterFileNames gPath_monplane_m4007_anm_narc;

#endif /* GAME_MONSTER_FILE_NAMES_H_ */

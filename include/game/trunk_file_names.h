/* game/trunk_file_names.h: the file names of the trunk and the recipe list, one after another
 * without padding. Used by gTrunkBackgrounds, gTrunkSprites and gRecipeListSprites.
 *
 * Each .inc file lists the names of one table. A member has the length of its text, so the lists
 * give both the type and the data. One struct holds them all, which fixes their order and leaves
 * no gaps. The symbol is that of the first name.
 *
 * A member is called after its file, except cardPicture: its file is called "0000", so it has the
 * name of its use, the card picture of the trunk and the recipe list. */
#ifndef GAME_TRUNK_FILE_NAMES_H_
#define GAME_TRUNK_FILE_NAMES_H_

#define FILE_NAME(member, text) char member[sizeof(text)];
typedef struct {
    struct {
#include "game/trunk_backgrounds_names.inc"
    } backgrounds;
    struct {
#include "game/trunk_sprites_names.inc"
    } sprites;
    struct {
#include "game/trunk_icons_names.inc"
    } icons;
} TrunkFileNames;                   /* 0x482 bytes */
#undef FILE_NAME

extern TrunkFileNames gPath_trunk_base01_LZ5bg;

#endif /* GAME_TRUNK_FILE_NAMES_H_ */

/* game/ov018_core.h: overlay 18, the title screen.
 *
 * First an animation that a key or a touch skips: the logo and the subtitle slide in, large and
 * on both screens, and out again; then both come together, small, on the upper screen. After it
 * the menu with "Continue" and "New Game", or only "New Game" when there is no saved game. A new
 * game asks before it erases the old one. The scene also ends when the music does.
 *
 * The files are in /Title; the table of scenes in main (gSceneTable) calls it "title". */
#ifndef GAME_OV018_CORE_H_
#define GAME_OV018_CORE_H_

#include "scene2d.h"

/* gOv018_BgFiles[version][] */
enum {
    BG_LOGO, BG_SUBTITLE,               /* large */
    BG_SMALL_LOGO, BG_SMALL_SUBTITLE,
    BG_TITLE,                           /* both small ones in one picture */
    BG_COPYRIGHT,
    BG_SKY, BG_ISLAND,                  /* behind the others: upper and lower screen */
    BG_FILES
};

/* The version of the game, which main takes from the last letter of the game code: J, E or P. */
enum { VERSION_JAPANESE, VERSION_AMERICAN, VERSION_EUROPEAN, VERSIONS };

/* The two sprite sets. */
enum { SPRITES_MENU, SPRITES_WHIRL, SPRITE_SETS };

extern char *gOv018_BgFiles[VERSIONS][BG_FILES];
/* One table {ncgr, nclr, nanr, ncer}[language][set] of paths, reached through a label for each
 * column. */
extern char *gOv018_SpriteNcgrFiles[][SPRITE_SETS][4], *gOv018_SpriteNclrFiles[][SPRITE_SETS][4],
    *gOv018_SpriteNanrFiles[][SPRITE_SETS][4], *gOv018_SpriteNcerFiles[][SPRITE_SETS][4];

/* How wide the words of the menu are in each language, in pixels. */
extern const u16 gOv018_ContinueWidths[LANGUAGES], gOv018_SelectedContinueWidths[LANGUAGES];
extern const u16 gOv018_NewGameWidths[LANGUAGES], gOv018_SelectedNewGameWidths[LANGUAGES];

/* A step of the scene runs once a frame and returns 1 when it is finished. */
typedef int (*Ov018Step)(void);
extern Ov018Step gOv018_TitleSteps[];

/* The steps, in order. */
extern int Ov018_InitTitle(void);
extern int Ov018_LoadTitleBackgrounds(void);
extern int Ov018_FadeInTitle(void);
extern int Ov018_RunTitle(void);
extern int Ov018_FadeOutTitle(void);
extern int Ov018_FinishTitle(void);

extern void Ov018_Rgb555ToHsv(int rgb555, int *hue, int *saturation, int *value);
extern u16 Ov018_HsvToRgb555(int hue, int saturation, int value);
/* The number of colours in the lower half, the amount (0 to 0xff) in the upper half. */
extern void Ov018_DarkenColours(u16 *src, u16 *dest, u32 countAndAmount);
extern void Ov018_BrightenColours(u16 *src, u16 *dest, u32 countAndAmount);

#endif /* GAME_OV018_CORE_H_ */

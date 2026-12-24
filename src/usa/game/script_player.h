/* game/script_player.h: the script player of main, which runs lists of commands for pictures and
 * 3D cards. Used by overlays 7 (attack effects), 9 (passwords) and 21 (credits). */
#ifndef GAME_SCRIPT_PLAYER_H_
#define GAME_SCRIPT_PLAYER_H_

#include "game/types.h"

/* A script that is running, one of the objects in it, and the values of an object. */
typedef struct {
    int type;
    int object;
    int unk8;
} ScriptEntry;
typedef struct {
    char pad00[0x14];
    int count;
    ScriptEntry entries[1];
} Script;
enum { OBJECT_BACKGROUND = 4, OBJECT_3D = 3 };      /* types */
enum {
    VALUE_FLAGS,
    VALUE_PICTURE = 2,
    VALUE_X, VALUE_Y, VALUE_Z,
    VALUE_ALPHA = 11,               /* 0 to 31 */
    VALUE_DELAY,                    /* frames before the object appears */
    VALUE_LOOK                      /* a variant of the object: overlay 7, size and position */
};

extern int func_02021010(void);                     /* initialises */
extern int func_02021064(void);                     /* closes everything */
extern int func_020210c8(void);                     /* updates */
extern int func_02021104(void);                     /* draws */
extern int func_0202113c(int option, int value);
extern int func_02021160(int type, int count);      /* how many objects of a type to allow */
extern Script *func_02021174(const u32 *commands);  /* opens a script */
extern int func_02021428(Script *script);           /* starts it */
extern int func_02021278(Script *script);           /* closes it */
/* The callback gets arg when the script is closed. */
extern int func_020215fc(Script *script, void *callback, void *arg);
extern int func_02021584(Script *script);           /* is it still open? */
extern int func_0202160c(Script *script, int type, int index);      /* finds an object */
extern void func_0202165c(void *object, int value, int number);     /* sets a value */
extern int func_02021668(void *object, int value);                  /* gets it */
extern int func_020221e0(u32 value, u32 number);    /* sets a shared value */
extern int func_020221f8(int value);                /* gets it */
extern int func_02022228(int index, int path);      /* a file name for the scripts */

#endif /* GAME_SCRIPT_PLAYER_H_ */

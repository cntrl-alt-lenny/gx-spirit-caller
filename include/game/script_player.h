/* game/script_player.h: the script player of main, which runs lists of commands for pictures and
 * 3D cards. Used by overlays 7 (attack effects), 9 (passwords) and 21 (credits). */
#ifndef GAME_SCRIPT_PLAYER_H_
#define GAME_SCRIPT_PLAYER_H_

#include "types.h"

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

extern int func_02021064(void);                     /* initialises */
extern int func_020210b8(void);                     /* closes everything */
extern int func_0202111c(void);                     /* updates */
extern int func_02021158(void);                     /* draws */
extern int func_02021190(int option, int value);
extern int func_020211b4(int type, int count);      /* how many objects of a type to allow */
extern Script *func_020211c8(const u32 *commands);  /* opens a script */
extern int func_0202147c(Script *script);           /* starts it */
extern int func_020212cc(Script *script);           /* closes it */
/* The callback gets arg when the script is closed. */
extern int func_02021650(Script *script, void *callback, void *arg);
extern int func_020215d8(Script *script);           /* is it still open? */
extern int func_02021660(Script *script, int type, int index);      /* finds an object */
extern void func_020216b0(void *object, int value, int number);     /* sets a value */
extern int func_020216bc(void *object, int value);                  /* gets it */
extern int func_02022234(u32 value, u32 number);    /* sets a shared value */
extern int func_0202224c(int value);                /* gets it */
extern int func_0202227c(int index, int path);      /* a file name for the scripts */

#endif /* GAME_SCRIPT_PLAYER_H_ */

/* game/script_player.h: the script player of main, which runs lists of commands for pictures and
 * 3D cards. Used by overlays 7 (attack effects), 9 (passwords) and 21 (credits). */
#ifndef GAME_SCRIPT_PLAYER_H_
#define GAME_SCRIPT_PLAYER_H_

#include "game/types.h"

/* A script in the data: SCRIPT_BEGIN, its parts, SCRIPT_END. The kind of a part, 0 to 6, picks the
 * function that opens its commands (Script_CreateObjects). */
#define SCRIPT_BEGIN 0xf1000000
#define SCRIPT_END 0xf0000000
typedef struct {
    const void *commands;
    unsigned int kind;
} ScriptPart;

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

extern int ScriptPlayer_Init(void);                     /* initialises */
extern int ScriptPlayer_Finish(void);                     /* closes everything */
extern int ScriptPlayer_Update(void);                     /* updates */
extern int ScriptPlayer_Draw(void);                     /* draws */
extern int ScriptPlayer_SetOption(int option, int value);
extern int ScriptPlayer_SetObjectLimit(int type, int count);      /* how many objects of a type to allow */
extern Script *Script_Open(const u32 *commands);  /* opens a script */
extern int Script_Start(Script *script);           /* starts it */
extern int Script_Close(Script *script);           /* closes it */
/* The callback gets arg when the script is closed. */
extern int Script_SetCloseCallback(Script *script, void *callback, void *arg);
extern int Script_IsOpen(Script *script);           /* is it still open? */
extern int Script_FindObject(Script *script, int type, int index);      /* finds an object */
extern void ScriptObject_SetValue(void *object, int value, int number);     /* sets a value */
extern int func_02021668(void *object, int value);                  /* gets it */
extern int Script_SetSharedValue(u32 value, u32 number);    /* sets a shared value */
extern int Script_GetSharedValue(int value);                /* gets it */
extern int Script_SetPath(int index, int path);      /* a file name for the scripts */

#endif /* GAME_SCRIPT_PLAYER_H_ */

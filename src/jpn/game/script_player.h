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

typedef union {
    struct {
        unsigned int begin;
        ScriptPart parts[1];
        unsigned int end;
    } data;
    unsigned int words[4];
} CardTextViewScript;

extern CardTextViewScript gCardTextViewScript;

typedef union {
    struct {
        u32 begin;
        ScriptPart parts[2];
        u32 end;
    } data;
    u32 words[6];
} StaffRollScript;

extern StaffRollScript gStaffRollScript;
extern u32 gStaffRollEffectCommands[];
extern u32 gStaffRollBackgroundCommands[];

enum { SCRIPT_SLOTS = 8, SCRIPT_OBJECTS = 128, SCRIPT_TYPES = 7, SCRIPT_SHARED_VALUES = 32 };

typedef struct {
    int type;
    void *object;
    union {
        const void *commands;
        u32 word;                   /* the end marker is checked before using the pointer */
    };
} ScriptEntry;
typedef struct Script {
    union {
        u32 flags;
        struct {
            u32 paused : 1, checkEvents : 1, : 30;
        };
    };
    const u32 *commands;            /* zero marks a free slot */
    u32 requests;
    void (*callback)();
    void *arg;
    int count;
    ScriptEntry entries[SCRIPT_OBJECTS];
} Script;                           /* 0x618 bytes */

typedef struct {
    int state, current, users;
    int options[3];
    int limits[SCRIPT_TYPES];
    Script slots[SCRIPT_SLOTS];     /* 0x34 */
} ScriptPlayer;                     /* 0x30f4 bytes */
extern ScriptPlayer gScriptPlayer;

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
extern Script *Script_Open(const u32 *script);  /* opens a script */
extern int Script_Start(Script *script);           /* starts it */
extern int Script_Close(Script *slot);           /* closes it */
/* Each callback takes one pointer. The attack scene passes a Script ** and the
 * duel passes an int *, so leave the callback's parameter type open here. */
extern int Script_SetCloseCallback(Script *script, void (*callback)(), void *arg);
extern int Script_IsOpen(Script *script);           /* is it still open? */
extern void *Script_FindObject(Script *script, int type, int index);      /* finds an object */
extern void ScriptObject_SetValue(void *object, int index, int value);     /* sets a value */
extern int ScriptObject_GetValueThunk(void *object, int index);                  /* gets it */
extern int Script_SetSharedValue(u32 index, u32 value);    /* sets a shared value */
extern int Script_GetSharedValue(int index);                /* gets it */
extern int Script_SetPath(int index, const char *path);      /* a file name for the scripts */

#endif /* GAME_SCRIPT_PLAYER_H_ */

#ifndef GAME_SCRIPT_STATE_H_
#define GAME_SCRIPT_STATE_H_

#include "script_player.h"

enum { PLAYER_STOPPED, PLAYER_RUNNING, PLAYER_DRAW_ONLY };
enum { REQUEST_CLOSE = 1, REQUEST_PAUSE = 2, REQUEST_START = 4, REQUEST_REPLACED = 8 };
enum { OPERAND_NUMBER, OPERAND_VALUE };
enum { SCRIPT_EVENTS = 4, SCRIPT_CALLS = 4, SCRIPT_ITEMS = 256 };

/* ScriptEntry.type; OBJECT_3D and OBJECT_BACKGROUND are in script_player.h. */
enum { OBJECT_SHARED, OBJECT_CAMERA, OBJECT_LIGHTS, OBJECT_EFFECT = 6 };
#define OBJECT_SPRITE 5

/* ScriptPlayer.options that leave objects out: the camera, lights and models, or the backgrounds
 * and sprites. */
enum { OPTION_NO_3D = 1, OPTION_NO_2D = 2 };

/* The set and copy commands leave the shared values from here on alone. */
enum { SCRIPT_WRITABLE_SHARED_VALUES = 28 };

/* ScriptObject_Calculate */
enum {
    SC_ADD, SC_SUBTRACT, SC_MULTIPLY, SC_DIVIDE, SC_REMAINDER, SC_AND, SC_OR,
    SC_XOR, SC_RANDOM, SC_ABS, SC_DIGITS, SC_COS, SC_SIN
};

/* The branch and request commands of ScriptObject_RunCommand */
enum { SC_BRANCH_JUMP, SC_BRANCH_CALL, SC_BRANCH_REPLACE };
enum { SC_CLOSE, SC_PAUSE, SC_START };

typedef struct ScriptObjectState {
    union {
        u32 *pc;
        const void *commands;       /* initial address from the script entry */
    };
    int timer;
    short values[32];
    u32 *events[SCRIPT_EVENTS];
    u32 *stack[SCRIPT_CALLS];
} ScriptObjectState;

typedef struct {
    int id;
    union {
        int motionData[3];
        struct ScriptMotionCommand *command;
    };
} ScriptItemState;

enum { LOAD_TEXTURE, LOAD_BACKGROUND, LOAD_SPRITE };    /* ScriptLoadRequest.type */
enum { SCRIPT_LOADS = 0x90 };

#include "script_load_request.h"

typedef struct {
    u32 frame;
    u32 seed;                       /* starts with the low half of the frame count */
    short values[SCRIPT_SHARED_VALUES];
    ScriptItemState items[SCRIPT_ITEMS];
    ScriptObjectState objects[1];   /* 0x1048: the shared ones; limit says how many are used */
    int limit;
    const char *paths[69];          /* highest index set by the duel effects is 68 */
    char pad11c8[0xec];
    ScriptLoadRequest loads[SCRIPT_LOADS];      /* 0x12b4: a ring */
    short loadEnd, loadStart;       /* 0x3474 */
    int billboardMatrix[12];        /* 0x3478 */
} ScriptShared;                     /* 0x34a8 bytes */
extern ScriptShared gScriptShared;

extern int Script_InitShared(int limit);
extern int Script_CreateObjects(Script *script, const u32 *list);
extern int Script_CountFrame(void);
extern int ScriptObject_GetValue(ScriptObjectState *object, int index);
extern int ScriptObject_ReadOperand(ScriptObjectState *object, int mode, int operand);
extern int ScriptObject_WriteLocalValue(ScriptObjectState *object, int index, u32 value); /* writes 16 bits */
extern int Script_SetRequestFlags(int request);     /* queues a request on the current script */

#endif /* GAME_SCRIPT_STATE_H_ */

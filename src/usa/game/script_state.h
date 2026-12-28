#ifndef GAME_SCRIPT_STATE_H_
#define GAME_SCRIPT_STATE_H_

#include "script_player.h"

enum { PLAYER_STOPPED, PLAYER_RUNNING, PLAYER_DRAW_ONLY };
enum { REQUEST_CLOSE = 1, REQUEST_PAUSE = 2, REQUEST_START = 4, REQUEST_REPLACED = 8 };
enum { OPERAND_NUMBER, OPERAND_VALUE };
enum { SCRIPT_EVENTS = 4, SCRIPT_CALLS = 4, SCRIPT_ITEMS = 256 };

typedef struct ScriptObjectState {
    u32 *pc;
    int timer;
    short values[32];
    u32 *events[SCRIPT_EVENTS];
    u32 *stack[SCRIPT_CALLS];
} ScriptObjectState;

typedef struct {
    int id, unk04[3];
} ScriptItemState;

enum { LOAD_TEXTURE, LOAD_BACKGROUND, LOAD_SPRITE };    /* ScriptLoadRequest.type */
enum { SCRIPT_LOADS = 0x90 };

/* A file a script object waits for. */
typedef struct ScriptLoadRequest {
    int type;
    signed char name[0x20];
    int texture, palette;           /* where in video memory, -1: leave it out */
    void **out;                     /* not for textures: the load record, its file comes first */
    void (*callback)(void *arg);
    void *arg;                      /* the object that waits */
    void *data;                     /* the file while it is in memory */
} ScriptLoadRequest;                /* 0x3c bytes */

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

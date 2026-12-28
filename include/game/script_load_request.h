#ifndef GAME_SCRIPT_LOAD_REQUEST_H_
#define GAME_SCRIPT_LOAD_REQUEST_H_

#include "background_load.h"

/* A file a script object waits for. */
typedef struct ScriptLoadRequest {
    int type;
    char name[0x20];
    int texture, palette;           /* where in video memory, -1: leave it out */
    GraphicsLoadRequest *out;                     /* not for textures: the load record, its file comes first */
    void (*callback)(void *arg);
    void *arg;                      /* the object that waits */
    void *data;                     /* the file while it is in memory */
} ScriptLoadRequest;                /* 0x3c bytes */

extern int LoadQueue_AddOrReplace(ScriptLoadRequest *entry);

#endif

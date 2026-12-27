#include "../game/script_state.h"

#include <nitro/mi.h>

typedef struct Obj27144 Obj27144;
typedef struct Obj28804 Obj28804;
ScriptPlayer data_02194260 = {0};

extern int Script_UpdateAll(ScriptPlayer *player);
extern int Script_DrawAll(ScriptPlayer *player);
/* Each object type has its own setup, release and close routines. */
extern int Script_ClearSharedObjects(void);
extern int Script_ReleaseSharedObject(int *p);
extern int Script_InitCameraPool(int count);
extern int Script_FreeCameraPool(void);
extern int Script_ReleaseCamera(int *p);
extern int Script_InitLightPool(int count);
extern int Script_FreeLightPool(void);
extern int Script_ReleaseLightSet(int *value);
extern int Script_InitModelPool(int count);
extern int Script_FreeModelPool(void);
extern int Script_ReleaseModel(void *p);
extern int Script_InitBackgroundPool(int count);
extern int Script_FreeBackgroundPool(void);
extern int Script_ReleaseBackground(Obj27144 *p);
extern int Script_InitSpritePool(int count);
extern int Script_FreeSpritePool(void);
extern int Script_ReleaseSprite(Obj28804 *p);
extern int Script_InitEffectPool(int count);
extern int Script_FreeEffectPool(void);
extern int Script_ReleaseEffect(int *p);

int ScriptPlayer_Update(void) {
    ScriptPlayer *player = &data_02194260;

    switch (player->state) {
    case PLAYER_STOPPED: break;
    case PLAYER_RUNNING: Script_UpdateAll(player); break;
    case PLAYER_DRAW_ONLY: break;
    }
    return 1;
}

int ScriptPlayer_Draw(void) {
    ScriptPlayer *player = &data_02194260;

    switch (player->state) {
    case PLAYER_STOPPED: break;
    case PLAYER_RUNNING:
    case PLAYER_DRAW_ONLY: Script_DrawAll(player); break;
    }
    return 1;
}

int ScriptPlayer_SetOption(int option, int value) {
    data_02194260.options[option] = value;
    return 1;
}

/* Read a player option. */
int ScriptPlayer_GetOption(int option) {
    return data_02194260.options[option];
}

int ScriptPlayer_SetObjectLimit(int type, int count) {
    data_02194260.limits[type] = count;
    return 1;
}

Script *Script_Open(const u32 *script) {
    ScriptPlayer *player = &data_02194260;
    Script *slot;
    int i = 0;

    /* The caller must leave a free slot. The original uses the index even at the limit. */
    for (;;) {
        if (player->slots[i].commands == 0) {
            break;
        }
        if (++i >= SCRIPT_SLOTS) {
            break;
        }
    }
    slot = &player->slots[i];
    Fill32(0, slot, sizeof(Script));
    slot->commands = script;
    if (player->users == 0) {
        Script_InitShared(player->limits[0]);
        if (ScriptPlayer_GetOption(1) == 0) {
            Script_InitCameraPool(player->limits[1]);
            Script_InitLightPool(player->limits[2]);
            Script_InitModelPool(player->limits[3]);
        }
        if (ScriptPlayer_GetOption(2) == 0) {
            Script_InitBackgroundPool(player->limits[4]);
            Script_InitSpritePool(player->limits[5]);
        }
        Script_InitEffectPool(player->limits[6]);
    }
    for (;;) {
        if ((*script >> 24) == 0) {
            return 0;
        }
        if ((*script >> 24) == (SCRIPT_BEGIN >> 24)) {
            slot->count = Script_CreateObjects(slot, script);
            break;
        }
        script++;
    }
    player->users += 1;
    return slot;
}

int Script_Close(Script *slot) {
    ScriptPlayer *player = &data_02194260;
    int i;
    ScriptEntry *entry;
    if (player->state == PLAYER_STOPPED) {
        return 1;
    }
    if (slot->commands == 0) {
        return 0;
    }
    for (i = 0; i < slot->count; i++) {
        entry = &slot->entries[i];
        switch (entry->type) {
        case 0: Script_ReleaseSharedObject(entry->object); break;
        case 1: Script_ReleaseCamera(entry->object); break;
        case 2: Script_ReleaseLightSet(entry->object); break;
        case 3: Script_ReleaseModel(entry->object); break;
        case 4: Script_ReleaseBackground(entry->object); break;
        case 5: Script_ReleaseSprite(entry->object); break;
        case 6: Script_ReleaseEffect(entry->object); break;
        }
    }
    if (slot->callback != 0) {
        slot->callback(slot->arg);
    }
    Fill32(0, slot, sizeof(Script));
    if (--player->users == 0) {
        player->state = PLAYER_STOPPED;
        Script_ClearSharedObjects();
        if (ScriptPlayer_GetOption(1) == 0) {
            Script_FreeCameraPool();
            Script_FreeLightPool();
            Script_FreeModelPool();
        }
        if (ScriptPlayer_GetOption(2) == 0) {
            Script_FreeBackgroundPool();
            Script_FreeSpritePool();
        }
        Script_FreeEffectPool();
    }
    return 1;
}

/* Pause the slot and keep drawing the other scripts. */
int ScriptPlayer_PauseUpdates(Script *slot) {
    ScriptPlayer *player = &data_02194260;
    if (player->state != PLAYER_RUNNING) {
        return 1;
    }
    if (slot->commands == 0) {
        return 0;
    }
    slot->paused = 1;
    player->state = PLAYER_DRAW_ONLY;
    return 1;
}

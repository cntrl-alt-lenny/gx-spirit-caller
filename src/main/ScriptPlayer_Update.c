/* The script player: up to SCRIPT_SLOTS scripts at once. The first Script_Open makes the object
 * pools, the last Script_Close frees them. */
#include "game/script_layers.h"
#include "game/script_views.h"
#include "game/script_objects.h"

#include <nitro/mi.h>

ScriptPlayer gScriptPlayer = {0};

int ScriptPlayer_Update(void) {
    ScriptPlayer *player = &gScriptPlayer;

    switch (player->state) {
    case PLAYER_STOPPED:
        break;
    case PLAYER_RUNNING:
        Script_UpdateAll(player);
        break;
    case PLAYER_DRAW_ONLY:
        break;
    }
    return 1;
}

int ScriptPlayer_Draw(void) {
    ScriptPlayer *player = &gScriptPlayer;

    switch (player->state) {
    case PLAYER_STOPPED:
        break;
    case PLAYER_RUNNING:
    case PLAYER_DRAW_ONLY:
        Script_DrawAll(player);
        break;
    }
    return 1;
}

/* Options 1 and 2, when not 0, leave out the pools of the 3D and of the 2D objects. */
int ScriptPlayer_SetOption(int option, int value) {
    gScriptPlayer.options[option] = value;
    return 1;
}

/* Read a player option. */
int ScriptPlayer_GetOption(int option) {
    return gScriptPlayer.options[option];
}

/* How many objects of a type (0 to 6) the pools made by the next first Script_Open hold. */
int ScriptPlayer_SetObjectLimit(int type, int count) {
    gScriptPlayer.limits[type] = count;
    return 1;
}

/* Takes a free slot for the script and makes its objects. Returns the slot, or null when the
 * commands end before SCRIPT_BEGIN. */
Script *Script_Open(const u32 *script) {
    ScriptPlayer *player = &gScriptPlayer;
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
        Script_InitShared(player->limits[OBJECT_SHARED]);
        if (ScriptPlayer_GetOption(OPTION_NO_3D) == 0) {
            Script_InitCameraPool(player->limits[OBJECT_CAMERA]);
            Script_InitLightPool(player->limits[OBJECT_LIGHTS]);
            Script_InitModelPool(player->limits[OBJECT_3D]);
        }
        if (ScriptPlayer_GetOption(OPTION_NO_2D) == 0) {
            Script_InitBackgroundPool(player->limits[OBJECT_BACKGROUND]);
            Script_InitSpritePool(player->limits[OBJECT_SPRITE]);
        }
        Script_InitEffectPool(player->limits[OBJECT_EFFECT]);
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

/* Releases the objects of a script, calls its callback and empties the slot. Returns 0 for an
 * empty slot. */
int Script_Close(Script *slot) {
    ScriptPlayer *player = &gScriptPlayer;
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
        case OBJECT_SHARED:
            Script_ReleaseSharedObject(entry->object);
            break;
        case OBJECT_CAMERA:
            Script_ReleaseCamera(entry->object);
            break;
        case OBJECT_LIGHTS:
            Script_ReleaseLightSet(entry->object);
            break;
        case OBJECT_3D:
            Script_ReleaseModel(entry->object);
            break;
        case OBJECT_BACKGROUND:
            Script_ReleaseBackground(entry->object);
            break;
        case OBJECT_SPRITE:
            Script_ReleaseSprite(entry->object);
            break;
        case OBJECT_EFFECT:
            Script_ReleaseEffect(entry->object);
            break;
        }
    }
    if (slot->callback != 0) {
        slot->callback(slot->arg);
    }
    Fill32(0, slot, sizeof(Script));
    if (--player->users == 0) {
        player->state = PLAYER_STOPPED;
        Script_ClearSharedObjects();
        if (ScriptPlayer_GetOption(OPTION_NO_3D) == 0) {
            Script_FreeCameraPool();
            Script_FreeLightPool();
            Script_FreeModelPool();
        }
        if (ScriptPlayer_GetOption(OPTION_NO_2D) == 0) {
            Script_FreeBackgroundPool();
            Script_FreeSpritePool();
        }
        Script_FreeEffectPool();
    }
    return 1;
}

/* Pause the slot and keep drawing the other scripts. */
int ScriptPlayer_PauseUpdates(Script *slot) {
    ScriptPlayer *player = &gScriptPlayer;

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

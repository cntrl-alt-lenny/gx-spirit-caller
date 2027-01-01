#include "game/card_file_data.h"
#include "game/card_properties.h"
#include "game/graphics_file.h"
#include "game/script_objects.h"
#include "game/script_state.h"

extern int String_Find(const char *text, const char *pattern);
extern void *Card_LoadTexture16(int card);
extern void *MonsterPicture_Load(char *path);

/* Handles the next load. LOADS_READ stops after reading a file; LOADS_COPY only handles one that is
 * in memory already. */
int LoadQueue_Run(int mode) {
    ScriptShared *shared = &gScriptShared;
    ScriptLoadRequest *entry;

    if (gScriptShared.loadStart == gScriptShared.loadEnd) {
        return 0;
    }
    entry = &shared->loads[shared->loadStart];
    if (entry->data == 0) {
        if (mode == LOADS_COPY) {
            return 0;
        }
        /* The names of card pictures hold the four digits of the card number. */
        switch (entry->type) {
        case LOAD_TEXTURE:
            if (String_Find(entry->name, gCardTexture16PathMarker) >= 0) {
                entry->data = Card_LoadTexture16((entry->name[8] - '0') * 1000 +
                    (entry->name[9] - '0') * 100 + (entry->name[10] - '0') * 10 +
                    (entry->name[11] - '0'));
            } else if (String_Find(entry->name, gLoadQueueCard128Folder) >= 0) {
                entry->data = Card_LoadTexture128((entry->name[9] - '0') * 1000 +
                    (entry->name[10] - '0') * 100 + (entry->name[11] - '0') * 10 +
                    (entry->name[12] - '0'));
            } else if (String_Find(entry->name, gMonsterPictureFolder) >= 0) {
                entry->data = MonsterPicture_Load(entry->name);
            } else {
                entry->data = File_Load(entry->name, 4, 0);
            }
            break;
        case LOAD_BACKGROUND:
            entry->data = File_Load(entry->name, 4, 0);
            entry->out->file = entry->data;
            break;
        case LOAD_SPRITE:
            if (String_Find(entry->name, gLoadQueueCardPictureDir) >= 0) {
                entry->data = Card_LoadSmallPicture((entry->name[8] - '0') * 1000 +
                    (entry->name[9] - '0') * 100 + (entry->name[10] - '0') * 10 +
                    (entry->name[11] - '0'));
            } else {
                entry->data = File_Load(entry->name, 4, 0);
            }
            entry->out->file = entry->data;
            break;
        }
        if (mode == LOADS_READ) {
            return 1;
        }
    }
    switch (entry->type) {
    case LOAD_TEXTURE:
        Texture_Load(entry->data, entry->texture, entry->palette);
        break;
    case LOAD_BACKGROUND:
    case LOAD_SPRITE:
        GraphicsLoad_Run(entry->out);
        break;
    }
    Memory_Free(entry->data);
    entry->data = 0;
    if (entry->callback) {
        entry->callback(entry->arg);
    }
    shared->loadStart = 1 + shared->loadStart;
    if (shared->loadStart >= SCRIPT_LOADS) {
        shared->loadStart = 0;
    }
    return 1;
}

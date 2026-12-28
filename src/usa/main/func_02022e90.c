/* Mode 1 stops after reading. Mode 2 only processes data already in memory. */
typedef struct LoadRequest {
    int type;
    signed char name[0x20];
    int texture, palette;
    void **out;
    void (*callback)(void *arg);
    void *arg;
    void *data;
} LoadRequest;

typedef struct {
    char pad0[0x12b4];
    LoadRequest entries[0x90];
    short end, start;
} LoadQueue;

extern LoadQueue gScriptShared;
extern char gCardTexture16PathMarker[], gLoadQueueCard128Folder[], gMonsterPictureFolder[], gLoadQueueCardPictureDir[];
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int String_Find(const void *text, const void *pattern);
extern int GraphicsLoad_Run(void *load);
struct GraphicsFile;                /* game/graphics_file.h */
extern int Texture_Load(struct GraphicsFile *file, int texture, int palette);
extern void *Card_LoadSmallPicture(int id);
extern void *Card_LoadTexture16(int card);
extern void *Card_LoadTexture128(int id);
extern void *MonsterPicture_Load(signed char *path);

int LoadQueue_Run(int mode) {
    LoadQueue *block = &gScriptShared;
    LoadRequest *entry;

    if (gScriptShared.start == gScriptShared.end) {
        return 0;
    }
    entry = &block->entries[block->start];
    if (entry->data == 0) {
        if (mode == 2) {
            return 0;
        }
        switch (entry->type) {
        case 0:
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
        case 1:
            entry->data = File_Load(entry->name, 4, 0);
            *entry->out = entry->data;
            break;
        case 2:
            if (String_Find(entry->name, gLoadQueueCardPictureDir) >= 0) {
                entry->data = Card_LoadSmallPicture((entry->name[8] - '0') * 1000 +
                    (entry->name[9] - '0') * 100 + (entry->name[10] - '0') * 10 +
                    (entry->name[11] - '0'));
            } else {
                entry->data = File_Load(entry->name, 4, 0);
            }
            *entry->out = entry->data;
            break;
        }
        if (mode == 1) {
            return 1;
        }
    }
    switch (entry->type) {
    case 0:
        Texture_Load(entry->data, entry->texture, entry->palette);
        break;
    case 1:
    case 2:
        GraphicsLoad_Run(entry->out);
        break;
    }
    Task_Invoke(entry->data);
    entry->data = 0;
    if (entry->callback) {
        entry->callback(entry->arg);
    }
    block->start = 1 + block->start;
    if (block->start >= 0x90) {
        block->start = 0;
    }
    return 1;
}

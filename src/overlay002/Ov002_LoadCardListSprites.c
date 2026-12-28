typedef struct {
    void *file;
    int unk4;
    int unk8;
    int tileOffset;
    short paletteOffset;
    short unk12;
    unsigned short flags;
    char pad16[6];
    unsigned int a : 8;
    unsigned int b : 8;
    char tail[8];
} SpriteLoad;
typedef struct { const char *path; int tileOffset; } SpriteFile;
extern SpriteFile gOv002_CardListSpriteFiles[];
extern int GraphicsLoad_Init(SpriteLoad *load);
extern void *File_Load(const char *path, int alignment, int group);
extern int GraphicsLoad_Run(SpriteLoad *load);
extern void Task_Invoke(void *block);

/* Loads the card list's 14 sprite files at their tile offsets, without palettes. */
void Ov002_LoadCardListSprites(void *menu) {
    SpriteLoad load;
    unsigned int i;

    for (i = 0; i < 14; i++) {
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv002_CardListSpriteFiles[i].path, 4, 0);
        load.flags = (load.flags & ~0xf) | 9;
        load.tileOffset = gOv002_CardListSpriteFiles[i].tileOffset;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        Task_Invoke(load.file);
    }
}

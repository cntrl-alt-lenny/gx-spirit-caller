typedef struct {
    void *task;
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
typedef struct { int resource; int tileOffset; } Entry;
extern Entry data_ov002_022cc564[];
extern int GraphicsLoad_Init(SpriteLoad *load);
extern void *File_Load(int path, int alignment, int group);
extern int GraphicsLoad_Run(SpriteLoad *load);
extern void Task_Invoke(void *block);

void Ov002_LoadCardListSprites(void *menu) {
    SpriteLoad load;
    unsigned int i;

    for (i = 0; i < 14; i++) {
        GraphicsLoad_Init(&load);
        load.task = File_Load(data_ov002_022cc564[i].resource, 4, 0);
        load.flags = (load.flags & ~0xf) | 9;
        load.tileOffset = data_ov002_022cc564[i].tileOffset;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        Task_Invoke(load.task);
    }
}

typedef struct {
    int file;
    char _pad_0x4[0x8];
    int tileOffset;
    short paletteOffset;
    unsigned short _pad_0x12;
    unsigned short flags;
    char _pad_0x16[0x28 - 0x16];
} PileLoad;

extern char gOv002_DeckPilePath[];
extern char gOv002_PileDigitsPath[];
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(void *load);
extern int GraphicsLoad_Run(void *load);
extern void Task_Invoke(void *block);

/* Loads the sprites of the deck pile and of the digits shown with the piles. */
void Ov002_LoadPileSprites(void) {
    PileLoad icons;

    void *iconFile = File_Load(gOv002_DeckPilePath, 4, 0);
    GraphicsLoad_Init(&icons);
    int iconFlags = icons.flags;
    icons.file = (int)iconFile;
    icons.flags = (iconFlags & ~0xf) | 9;
    icons.tileOffset = 0x800;
    icons.paletteOffset = 0x40;
    GraphicsLoad_Run(&icons);
    Task_Invoke(iconFile);
    PileLoad digits;
    void *digitFile = File_Load(gOv002_PileDigitsPath, 4, 0);
    GraphicsLoad_Init(&digits);
    int digitFlags = digits.flags;
    digits.tileOffset = 0x3600;
    digits.file = (int)digitFile;
    digits.flags = (digitFlags & ~0xf) | 9;
    digits.paletteOffset = 0xa0;
    GraphicsLoad_Run(&digits);
    Task_Invoke(digitFile);
}

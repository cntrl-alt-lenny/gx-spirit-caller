typedef struct {
    int file;
    char _pad_0x4[0x8];
    int offset;
    unsigned short unk10;
    unsigned short _pad_0x12;
    unsigned short flags;
    char _pad_0x16[0x28 - 0x16];
} PileLoad;

extern char data_ov002_022cba2c[];
extern char data_ov002_022cba40[];
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(void *load);
extern int GraphicsLoad_Run(void *load);
extern void Task_Invoke(void *block);

void Ov002_LoadPileSprites(void) {
    PileLoad icons;

    void *iconFile = File_Load(data_ov002_022cba2c, 4, 0);
    GraphicsLoad_Init(&icons);
    int iconFlags = icons.flags;
    icons.file = (int)iconFile;
    icons.flags = (iconFlags & ~0xf) | 9;
    icons.offset = 0x800;
    icons.unk10 = 0x40;
    GraphicsLoad_Run(&icons);
    Task_Invoke(iconFile);
    PileLoad digits;
    void *digitFile = File_Load(data_ov002_022cba40, 4, 0);
    GraphicsLoad_Init(&digits);
    int digitFlags = digits.flags;
    digits.offset = 0x3600;
    digits.file = (int)digitFile;
    digits.flags = (digitFlags & ~0xf) | 9;
    digits.unk10 = 0xa0;
    GraphicsLoad_Run(&digits);
    Task_Invoke(digitFile);
}

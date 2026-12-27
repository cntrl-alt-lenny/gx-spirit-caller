extern int File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(void *load);
extern int GraphicsLoad_Run(void *load);
extern void Task_Invoke(int block);

extern char data_ov002_022cba18[];

void Ov002_LoadHandArrows(void) {
    char load[40];
    int handle = File_Load(data_ov002_022cba18, 4, 0);

    GraphicsLoad_Init(load);
    {
        unsigned short flags = *(unsigned short *)(load + 0x14);
        flags = (flags & ~0xf) | 9;
        *(unsigned short *)(load + 0x14) = flags;
    }
    *(int *)(load + 0) = handle;
    {
        unsigned short flags2 = *(unsigned short *)(load + 0x14);
        flags2 |= 0x10;
        *(int *)(load + 0xc) = 0x400;
        *(unsigned short *)(load + 0x14) = flags2;
        *(unsigned short *)(load + 0x10) = 0x200;
    }
    GraphicsLoad_Run(load);
    Task_Invoke(handle);
}

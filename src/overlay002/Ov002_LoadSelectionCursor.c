typedef unsigned char  u8;
typedef unsigned short u16;

extern u16 data_ov002_022d1a9c;
extern char data_ov002_022cc32c[];
extern char data_ov002_022cc348[];

extern int GraphicsLoad_Init(void *load);
extern int File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Run(void *load);
extern void Task_Invoke(int block);
extern int func_ov002_022ae718(unsigned short *active);

void Ov002_LoadSelectionCursor(int unused0) {
    u8 load[0x28];
    int file;

    GraphicsLoad_Init(load);
    if (func_ov002_022ae718(&data_ov002_022d1a9c) != 0) {
        file = File_Load(data_ov002_022cc32c, 4, 0);
        *(short *)(load + 0x10) = -1;
    } else {
        file = File_Load(data_ov002_022cc348, 4, 0);
        *(short *)(load + 0x10) = 0x60;
    }
    *(int *)(load + 0x0) = file;
    *(u16 *)(load + 0x14) = (*(u16 *)(load + 0x14) & ~0xf) | 9;
    *(int *)(load + 0xc) = 0xb980;
    GraphicsLoad_Run(load);
    Task_Invoke(file);
}

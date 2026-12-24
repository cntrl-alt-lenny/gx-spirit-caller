extern int File_Load(void *table, int a, int b);
extern int GraphicsLoad_Init(void *buf);
extern int GraphicsLoad_Run(void *buf);
extern void Task_Invoke(int handle);

extern char data_ov002_022cb918[];

void func_ov002_0229d710(void) {
    char local[40];
    int handle = File_Load(data_ov002_022cb918, 4, 0);
    GraphicsLoad_Init(local);
    {
        unsigned short flags = *(unsigned short *)(local + 0x14);
        flags = (flags & ~0xf) | 9;
        *(unsigned short *)(local + 0x14) = flags;
    }
    *(int *)(local + 0) = handle;
    {
        unsigned short flags2 = *(unsigned short *)(local + 0x14);
        flags2 |= 0x10;
        *(int *)(local + 0xc) = 0x400;
        *(unsigned short *)(local + 0x14) = flags2;
        *(unsigned short *)(local + 0x10) = 0x200;
    }
    GraphicsLoad_Run(local);
    Task_Invoke(handle);
}

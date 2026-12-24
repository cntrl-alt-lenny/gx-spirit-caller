#include <nitro/os_format.h>

typedef signed char s8;
typedef int s32;
typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
    void *task;
    int f4, f8, fc;
    short f10;
    unsigned short f12, flags, f16;
    unsigned int f18;
    char tail[0xc];
} Desc;
extern int GraphicsLoad_Init(Obj *o);
extern int GraphicsLoad_Run(Desc *o);
extern void *File_Load(void *entry, int a, int b);
extern void Task_Invoke(void *p);
extern s8 *data_ov002_022ca4e4[];
extern s8 data_ov002_022cc764[];
void func_ov002_022ae2e0(void *arr, int idx, int target) {
    s8 buf[0x20];
    Desc d;
    void *task;
    if (target > 10) return;
    OS_SPrintf(buf, data_ov002_022cc764, data_ov002_022ca4e4[target]);
    task = File_Load(buf, 4, 0);
    GraphicsLoad_Init((Obj *)&d);
    d.task = task;
    d.flags = (d.flags & ~0xf) | 9;
    d.fc = (idx << 11) + 0x4080;
    d.f10 = -1;
    GraphicsLoad_Run(&d);
    Task_Invoke(task);
}

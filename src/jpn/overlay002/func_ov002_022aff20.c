#include <nitro/gx_load.h>

extern int File_Load(void *ptr, int a, int b);
extern int GraphicsFile_GetSpriteTiles(void *);
extern void Task_Invoke(int task);
extern char data_ov002_022cd65c[];
extern char data_ov002_022cc6d8[];
extern char data_ov002_022cc6f4[];

void func_ov002_022aff20(void *obj, int newval, int mode) {
    int *p = (int *)obj;
    if (p[0] != newval) {
        int flag = (p[0] < 0) ? 1 : 0;
        *(int *)((char *)obj + 0x10) = 0x100 - (flag << 7);
        p[0] = newval;
        *(int *)((char *)obj + 4) = 7;
    }
    if (*(int *)((char *)obj + 4) == mode) {
        return;
    }
    *(int *)((char *)obj + 4) = mode;
    if (mode == 7) {
        return;
    }
    void *ptr = (p[0] == *(int *)(data_ov002_022cd65c + 4)) ? (void *)data_ov002_022cc6d8 : (void *)data_ov002_022cc6f4;
    int result = File_Load(ptr, 4, 0);
    int base = GraphicsFile_GetSpriteTiles(result);
    GXS_LoadOBJ(base + mode * 0x400, 0x2c00, 0x400);
    Task_Invoke(result);
}

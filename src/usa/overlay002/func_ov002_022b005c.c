#include <nitro/gx_load.h>

extern void Touch_GetPoint(int *out_a, int *out_b);
extern void Touch_GetStartPoint(int *out_a, int *out_b);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
extern void *File_Load(void *ptr, int a, int b);
extern void Task_Invoke(void *p);
extern void *GraphicsFile_GetSpriteTiles(void *self);
extern int func_ov002_02259764(void);
extern int func_ov002_022aeb94(void *p, int a);
extern int func_ov002_022affc0(int *self, int arg1, int arg2, int arg3);
extern char data_ov002_022cc710[];
extern int data_ov002_022d0e4c[];
extern char data_ov002_022d19bc[];

static inline int is_busy(void) { return data_ov002_022d0e4c[53] > 0; }

void func_ov002_022b005c(int *p) {
    int old = p[2];
    int flags;
    int hit;
    int x, y;
    p[2] = -1;
    if ((unsigned int)is_busy() != 0 || data_ov002_022d0e4c[52] != 0) return;
    flags = func_ov002_02259764();
    if (flags == 0) return;
    if (Touch_IsHeld() == 0 && Touch_IsReleased() == 0) return;
    Touch_GetStartPoint(&x, &y);
    hit = func_ov002_022affc0(p, x, y, flags);
    if (hit < 0) return;
    Touch_GetPoint(&x, &y);
    if (hit != func_ov002_022affc0(p, x, y, flags)) return;
    p[2] = hit;
    if (old != hit) {
        void *task = File_Load(data_ov002_022cc710, 4, 0);
        char *base = GraphicsFile_GetSpriteTiles(task);
        GXS_LoadOBJ(base + ((p[2] - 2) << 10), 0x3000, 0x400);
        Task_Invoke(task);
    }
    if (Touch_IsReleased() == 0) return;
    func_ov002_022aeb94(data_ov002_022d19bc, hit);
}







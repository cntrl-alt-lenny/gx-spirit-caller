typedef unsigned char u8;
typedef unsigned short u16;
extern int Script_UpdateBackgroundPlanes(void *p);
extern int Script_FreeMotionSlot(int index);
extern void Task_InvokeLocked(void *block);

typedef struct Obj27ddc {
    char _p0[0xcc];
    short cc; /* 0xcc signed handle, -1=none */
    char _p1[0xcf - 0xce];
    u8 cf; /* 0xcf flag byte */
    void *d0; /* 0xd0 */
    char _p2[0xde - 0xd4];
    u16 b0 : 1, b1 : 1; /* 0xde */
} Obj27ddc;

int Script_UnloadBackground(Obj27ddc *p) {
    int h;

    p->b1 = 0;
    Script_UpdateBackgroundPlanes(p);
    h = p->cc;
    if (h >= 0) {
        Script_FreeMotionSlot(h);
        p->cc = -1;
        p->cf &= ~1;
    }
    if (p->d0) {
        Task_InvokeLocked(p->d0);
        p->d0 = 0;
    }
    p->b0 = 0;
    return 1;
}

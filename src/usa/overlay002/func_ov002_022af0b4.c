#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>

typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
struct Self { char pad[0x1c]; int entries[4]; int index; int f30; int f34; };
extern state_t gTextState;
extern int Task_PostLocked(void *arg0, int arg1, int arg2);
extern void Task_InvokeLocked(void *p);
extern void Text_InitArea(state_t *p, int a, int b);
extern void Text_DrawWithOutline(int a0, char *a1, int a2, int a3, int a4, int a5);
extern char *GameText_Get(int id);
void func_ov002_022af0b4(struct Self *self) {
    char *buf;
    int i;
    int offset;
    char *cursor;

    if (self->index < 0) return;
    buf = (char *)Task_PostLocked((void *)0x300, 4, 0);
    MIi_CpuClearFast(0, buf, 0x300);
    Text_InitArea(&gTextState, 12, 2);
    Text_DrawWithOutline((int)&gTextState, GameText_Get(self->entries[self->index] + 0x386), (int)buf, 1, 2, 12);
    self->f34 = *(int *)((char *)&gTextState + 8);
    DC_FlushRange(buf, 0x300);
    for (i = 0, offset = 0x5c80, cursor = buf; i < 3; offset += 0x100, cursor += 0x80, i++) {
        GXS_LoadOBJ(cursor, offset, 0x80);
        GXS_LoadOBJ(cursor + 0x180, 0x5c80 + (i * 2 + 1) * 0x80, 0x80);
    }
    Task_InvokeLocked(buf);
}






#include "../game/ov002_dialog.h"
#include <nitro/g2.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    void *task;
    int f4;
    int src;
    int dst;
    short size;
    u16 f12;
    unsigned short flags:4;
    unsigned short enable:1;
    unsigned short rest:11;
    unsigned int a:7;
    unsigned int b:7;
    unsigned int c:3;
    unsigned int r:15;
    char tail[0x0c];
} Desc;
extern char gOv002_PhaseChoicesBasePath[], gOv002_PhaseDialogPath2[];
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Desc *load);

void Ov002_DrawPhaseChoices(Ov002Dialog *self) {
    Desc load;
    int tileOffset;
    int i, j, k;

    GraphicsLoad_Init((Obj *)&load);
    void *t = File_Load(gOv002_PhaseChoicesBasePath, 4, 0);
    load.task = t;
    load.flags = 8;
    load.a = 4;
    load.b = self->row;
    tileOffset = 0xa040;
    load.dst = tileOffset;
    load.c = 7;
    load.size = 0x800;
    load.enable = 1;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.task);
    GraphicsLoad_Init((Obj *)&load);
    load.task = File_Load(gOv002_PhaseDialogPath2, 4, 0);
    load.flags = 8;
    load.src = (int)&self->work;
    load.dst = tileOffset + 0x1800;
    load.c = 7;
    load.size = 0x800;
    load.enable = 1;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.task);
    for (i = 0; i < 7; i++) {
        int offset = i * 4;
        int x = 4 + i * 4;
        if ((self->bits >> i) & 1) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 4; k++) {
                    u16 *map = (u16 *)G2S_GetBG3ScrPtr();
                    int tile = k + offset + 0x2e1 + j * 24;
                    u32 col = k + x;
                    u32 y = self->row + j;
                    (map + (y << 5))[col] = tile | 0x4000;
                }
            }
        }
    }
}

#include "game/ov002_dialog.h"
#include <nitro/mi.h>
#include <nitro/g2.h>

typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
 void *task; int f4; int f8; int fc;
 short f10; unsigned short f12;
 unsigned short f14;
 unsigned short f16;
 unsigned int f18;
 char tail[0xc];
} Desc;
extern char data_ov002_022cbc90[];
extern char data_ov002_022cbcac[];
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Desc *load);
extern void Task_Invoke(void *block);

void Ov002_DrawReplyFrame(Ov002Dialog *self, int lines) {
    int i;
    int base;
    int screen;
    int dest;
    unsigned int load[10];

    GraphicsLoad_Init((Obj *)&load);
    (*(void **)load) = File_Load(data_ov002_022cbc90, 4, 0);
    load[2] = (int)self->work;
    screen = 0xc440;
    load[3] = screen;
    (*(unsigned short *)((char *)load + 0x14)) = ((*(unsigned short *)((char *)load + 0x14)) &
            ~0xf) | 8;
    load[6] = (load[6] & ~0x1c000) | 0x1c000;
    (*(short *)((char *)load + 0x10)) = 0x600;
    (*(unsigned short *)((char *)load + 0x14)) = (*(unsigned short *)((char *)load + 0x14)) | 0x10;
    GraphicsLoad_Run((Desc *)load);
    Task_Invoke((*(void **)load));
    GraphicsLoad_Init((Obj *)&load);
    (*(void **)load) = File_Load(data_ov002_022cbcac, 4, 0);
    (*(unsigned short *)((char *)load + 0x14)) = ((*(unsigned short *)((char *)load + 0x14)) &
            ~0xf) | 9;
    screen += 0x540;
    load[3] = screen;
    (*(short *)((char *)load + 0x10)) = -1;
    GraphicsLoad_Run((Desc *)load);
    Task_Invoke((*(void **)load));
    base = self->row + 2;
    MIi_CpuCopyFast((int *)(self->frameRows[0]), (int *)((char *)G2S_GetBG3ScrPtr() + (base << 6)),
            0x40);
    for (i = 0; i < lines; i++) {
        dest = (char *)G2S_GetBG3ScrPtr() + ((base + 1 + i) << 6);
        MIi_CpuCopyFast(self->frameRows[1], (int *)dest, 0x40);
    }
    dest = (char *)G2S_GetBG3ScrPtr() + ((base + 1 + i) << 6);
    MIi_CpuCopyFast(self->frameRows[2], (int *)dest, 0x40);
}

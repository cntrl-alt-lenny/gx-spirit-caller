#include "game/ov002_dialog.h"

#include <nitro/mi.h>
#include <nitro/g2.h>

typedef unsigned short u16;
typedef struct {
    void *task;
    int f4;
    int *f8;
    int fc;
    short f10;
    u16 g12;
    u16 f14;
    u16 g16;
    unsigned f18;
    unsigned int a:8, b:8;
    char pad[8];
} LoadRequest;
extern char data_ov002_022cbc38[];
extern char data_ov002_022cbc54[];
extern char data_ov002_022cbc70[];
extern char data_ov002_022cbc88[];
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(LoadRequest *load);
extern int GraphicsLoad_Run(LoadRequest *load);
extern void Task_Invoke(void *block);

void Ov002_DrawDialogFrame(Ov002Dialog *dialog, int rows) {
    LoadRequest request;
    int direct = 0;
    int blocks;
    int tileOffset = 0xdc40;
    char *name;

    GraphicsLoad_Init(&request);
    switch (dialog->mode) {
    case PROMPT_REMAINING_LEVEL:
        blocks = 2;
        dialog->height = 2;
        name = data_ov002_022cbc38;
        break;
    case PROMPT_RESULT:
        dialog->height = 0x16;
        name = data_ov002_022cbc54;
        blocks = 7;
        direct = 1;
        break;
    default:
        if (dialog->mode < 0) {
            dialog->height = 0x15;
            name = data_ov002_022cbc70;
            blocks = 6;
            tileOffset = 0x1040;
            direct = 1;
        } else {
            name = data_ov002_022cbc88;
            blocks = 3;
        }
    }
    request.task = File_Load(name, 4, 0);
    request.f14 = (request.f14 & ~0xf) | 8;
    request.f8 = direct ? 0 : dialog->frameRows[0];
    request.fc = tileOffset;
    request.f18 = (request.f18 & ~0x1c000) | 0x1c000;
    request.f10 = blocks << 9;
    request.f14 |= 0x10;
    GraphicsLoad_Run(&request);
    Task_Invoke(request.task);
    if (direct) {
        return;
    }
    if (dialog->mode == PROMPT_REMAINING_LEVEL) {
        MIi_CpuCopyFast(dialog->frameRows[0], (int *)G2S_GetBG3ScrPtr(), 0x80);
        return;
    }
    {
        int middleRows;
        int i;
        int dest;
        dialog->height = rows;
        MIi_CpuCopyFast(dialog->frameRows[0], (int *)G2S_GetBG3ScrPtr(), 0x40);
        middleRows = rows - 2;
        i = 0;
        for (; i < middleRows; i++) {
            dest = (char *)G2S_GetBG3ScrPtr() + ((i + 1) << 6);
            MIi_CpuCopyFast(dialog->frameRows[1], (int *)dest, 0x40);
        }
        dest = (char *)G2S_GetBG3ScrPtr() + ((i + 1) << 6);
        MIi_CpuCopyFast(dialog->frameRows[2], (int *)dest, 0x40);
    }
}

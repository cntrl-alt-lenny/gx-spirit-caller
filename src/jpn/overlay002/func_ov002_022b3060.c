#include <nitro/gx_load.h>

typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct { void *file; int f4, f8, fc; short f10, f12; unsigned short f14; char tail[0x12]; } Config;
typedef struct { const char *name; int offset; } Entry;
extern Entry data_ov002_022ca680[];
extern char gSharedState[], data_ov002_022cc988[];
extern void *File_Load(const char *, int, int);
extern void Task_Invoke(void *p);
extern int GraphicsLoad_Init(Obj *o);
extern void *GraphicsFile_GetSpriteTiles(void *self);
extern int GraphicsLoad_Run(Config *);
extern int Link_GetKind(void);
void func_ov002_022b3060(char *self) {
    Config cfg;
    int count = 11;
    int i;
    void *file;
    int index;
    int enabled;
    if (Link_GetKind() != 2) count--;
    for (i = 0; i < count; i++) {
        file = File_Load(data_ov002_022ca680[i].name, 4, 0);
        GraphicsLoad_Init((Obj *)&cfg);
        cfg.f14 = (cfg.f14 & ~0xf) | 4;
        cfg.fc = data_ov002_022ca680[i].offset;
        cfg.file = file;
        cfg.f10 = -(i > 0);
        GraphicsLoad_Run(&cfg);
        Task_Invoke(file);
    }
    enabled = 1;
    if (*(int *)(gSharedState + 0xb88) != 1 && *(int *)(gSharedState + 0xb88) != 2) enabled = 0;
    if (enabled) {
        file = File_Load(data_ov002_022cc988, 4, 0);
        if (*(int *)(gSharedState + 0xb88) == 2) index = 3;
        else index = *(int *)(gSharedState + 0xb90);
        GX_LoadOBJ((char *)GraphicsFile_GetSpriteTiles(file) + index * 0x100, 0x3380, 0x100);
        Task_Invoke(file);
    }
}


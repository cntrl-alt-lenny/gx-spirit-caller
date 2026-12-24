#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct {
    int w0;
    char pad4[0x1c];
    int w20;
    char pad24[0x48];
    int w6c;
} State;

typedef struct {
    int f0;
    char pad4[4];
    int f8;
    void *fc;
    unsigned short h10;
    char pad12[2];
    unsigned short h14 : 4;
    char pad16[0x28 - 0x16];
} Req;

extern State gCardText;
extern char *data_020be8b8[];
extern char data_020c6c18[];
extern int *File_Load(char *a, int b, int c);
extern void Task_Invoke(void *p);
extern int GraphicsLoad_Init(void *p);
extern int Layer_GetTiles(int a);
extern int GraphicsLoad_Run(void *p);

void CardText_LoadIconPicture(int a) {
    Req r;
    char buf[0x20];
    if (gCardText.w20 == a + 0x16) {
        return;
    }
    gCardText.w20 = a + 0x16;
    if (a != 0) {
        OS_SPrintf(buf, data_020c6c18, data_020be8b8[a - 1]);
        GraphicsLoad_Init(&r);
        r.f0 = (int)File_Load(buf, 4, 0);
        r.h14 = gCardText.w6c;
        r.f8 = -1;
        r.fc = (void *)0x2160;
        r.h10 = 0x60;
        GraphicsLoad_Run(&r);
        Task_Invoke((void *)r.f0);
    } else {
        MIi_CpuClearFast(0, (char *)Layer_GetTiles(gCardText.w6c) + 0x2160, 0x80);
    }
}

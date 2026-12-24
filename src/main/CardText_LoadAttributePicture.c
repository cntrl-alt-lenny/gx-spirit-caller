/* CardText_LoadAttributePicture: latch a0 into gCardText.field_1c (no-op if unchanged).
 * If a0==0, tear down via Layer_GetTiles/MIi_CpuClearFast. Otherwise format
 * data_020be9c4[a0-1] through data_020c6d10, look up a task id, patch a
 * flags halfword, and invoke the task. */
#include <nitro/mi.h>
#include <nitro/os_format.h>

extern int data_020be9c4[];
extern char data_020c6d10[];
extern int GraphicsLoad_Init(void *p);
extern int File_Load(char *s, int a, int b);
extern int GraphicsLoad_Run(void *p);
extern void Task_Invoke(int task);
extern void *Layer_GetTiles(int p);

struct S0219ad48 {
    char pad[0x1c];
    int field_1c;
    char pad2[0x6c - 0x1c - 4];
    int field_6c;
};
extern struct S0219ad48 gCardText;

void CardText_LoadAttributePicture(int a0) {
    char buf[0x48];
    if (gCardText.field_1c == a0) {
        return;
    }
    gCardText.field_1c = a0;
    if (a0 == 0) {
        goto teardown;
    }
    OS_SPrintf(buf + 0x28, data_020c6d10, data_020be9c4[a0 - 1]);
    GraphicsLoad_Init(buf);
    *(int *)(buf) = File_Load(buf + 0x28, 4, 0);
    {
        unsigned short ip = *(unsigned short *)(buf + 0x14);
        unsigned short trunc = (unsigned short)gCardText.field_6c;
        ip = (ip & ~0xf) | (trunc & 0xf);
        *(unsigned short *)(buf + 0x14) = ip;
        *(int *)(buf + 8) = -1;
        *(int *)(buf + 0xc) = 0x20e0;
        *(unsigned short *)(buf + 0x10) = 0x40;
    }
    GraphicsLoad_Run(buf);
    Task_Invoke(*(int *)buf);
    return;
teardown:
    {
        void *p = Layer_GetTiles(gCardText.field_6c);
        MIi_CpuClearFast(0, (char *)p + 0xe0 + 0x2000, 0x80);
    }
}

/* CardText_LoadEffectPicture: format a card value via a lookup table, submit a command
 * record (GraphicsLoad_Run family, see ov006_core.h) built around it, and invoke
 * the resulting task. Sibling of CardText_LoadAttributePicture (same buf[0x48]/cmd shape). */
#include <nitro/os_format.h>

extern short data_020be9e8[];
extern char  data_020c6d28[];
extern int GraphicsLoad_Init(void *p);
extern int   File_Load(char *s, int a, int b);
extern int GraphicsLoad_Run(void *p);
extern void  Task_Invoke(int task);

struct S0219ad48 {
    char pad[0x6c];
    int  field_6c;
};
extern struct S0219ad48 gCardText;

void CardText_LoadEffectPicture(int a0, int a1) {
    char buf[0x48];
    short v = data_020be9e8[a1];
    OS_SPrintf(buf + 0x28, data_020c6d28, v);
    GraphicsLoad_Init(buf);
    *(int *)buf = File_Load(buf + 0x28, 4, 0);
    {
        unsigned short ip = *(unsigned short *)(buf + 0x14);
        unsigned short trunc = (unsigned short)gCardText.field_6c;
        ip = (ip & ~0xf) | (trunc & 0xf);
        *(unsigned short *)(buf + 0x14) = ip;
        *(int *)(buf + 8) = -1;
        *(int *)(buf + 0xc) = ((a0 << 2) + 0xf + 0x100) << 5;
        *(unsigned short *)(buf + 0x10) = (unsigned short)((a0 + 6) << 5);
    }
    GraphicsLoad_Run(buf);
    Task_Invoke(*(int *)buf);
}

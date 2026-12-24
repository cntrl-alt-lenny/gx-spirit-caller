#include <nitro/mi.h>
#include <nitro/os_format.h>
#include <runtime/string.h>

extern int *CardText_GetState(void);
extern int func_ov002_022b83b0(void *a, void *b, void *c);
extern int func_ov002_022a1674(void *p);
extern int func_02022b20(void *p);
extern void CardText_SetCard(int a);
extern void CardText_TurnPage(void);

extern char data_ov002_022d1a9c[];
extern char data_ov002_022ccad4[];
extern char data_ov002_022d10dc[];
extern struct { char pad[0x54]; unsigned short flags; } gKeys;

void func_ov002_022b51d4(int *obj, int idx) {
    char name[0x20];
    char buf[0x3c];

    if (CardText_GetState()[0] == 0) {
        return;
    }
    if (idx >= 0) {
        func_ov002_022b83b0(data_ov002_022d1a9c, obj + 1, obj + 2);
    }
    if (idx >= 0 && idx != CardText_GetState()[1]) {
        OS_SPrintf(name, data_ov002_022ccad4, idx);
        if (func_ov002_022a1674(data_ov002_022d10dc) != 0) {
            Fill32(0, buf, 0x3c);
            strcpy(buf + 4, name);
            *(int *)(buf + 0x24) = obj[1];
            *(int *)(buf + 0x28) = obj[2];
            func_02022b20(buf);
        }
    }
    CardText_SetCard(idx);
    if (gKeys.flags & 0x800) {
        CardText_TurnPage();
    }
}

#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct { char pad[0x18]; unsigned int f18; char pad2[4]; unsigned int f20; } state_02001d98_t;
extern void Text_SetLanguage(int arg);
extern void Text_SetSpacing(void *p,int b,int c);
extern void Text_SetSpaceWidth(state_02001d98_t *p,int v);
extern void Text_Draw(int a,char *b,int c,int d,int e,int f);
extern int Text_GetWidthWithAdvance(int a0,int a1,int a2);
extern int Text_GetWidthWithSpaces(char *a0,int a1,int a2);
extern char *GameText_Get(int id);
extern int Ov006_PrintNumber(int unused,int x,int value);
extern int Ov006_PrintWideNumber(int unused,unsigned char *out,int value);
extern char gOv006_CardStore[];
extern unsigned short data_ov006_02257428[];
extern struct { int pad; unsigned int mode:3; } gSave;
int Ov006_DrawTradeCount(char *obj) {
    char text[64];
    unsigned char number[32];
    char *buf;
    char *str = gOv006_CardStore;
    int count;
    int width;
    buf = G2S_GetBG3CharPtr();
    count = data_ov006_02257428[0x36];
    MIi_CpuClearFast(0,buf+0x40,0x800);
    Text_SetLanguage(gSave.mode);
    if (gSave.mode == 0) Text_SetSpacing(obj+4,9,0);
    else Text_SetSpaceWidth((state_02001d98_t *)(obj+4),5);
    if (gSave.mode != 0) str = GameText_Get(0x482);
    else if (count == 0) str = GameText_Get(0x47f);
    else if (count < 10) {
        if (gSave.mode == 0) Ov006_PrintWideNumber((int)str,number,10-count < 0 ? -(10-count) : 10-count);
        else Ov006_PrintNumber((int)str,(int)number,10-count < 0 ? -(10-count) : 10-count);
        OS_SPrintf(text,GameText_Get(0x480),number);
        str = text;
    } else str = GameText_Get(0x481);
    if (gSave.mode == 0) width = Text_GetWidthWithAdvance((int)str,10,9);
    else width = Text_GetWidthWithSpaces(str,10,5);
    Text_Draw((int)(obj+4),str,(int)(buf+0x40),164-width/2,4,10);
    Text_SetSpacing(obj+4,0,0);
    Text_SetSpaceWidth((state_02001d98_t *)(obj+4),-1);
    return 1;
}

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
/* This caller supplies a third argument although the C callee ignores it. */
extern int Ov006_PrintNumber(int unused,int x,int value);
extern int Ov006_PrintWideNumber(int unused,int x,int value);
extern char gOv006_CardStore[];
extern unsigned short data_ov006_02257428[];
extern struct { int pad; unsigned int mode:3; } gSave;
int Ov006_DrawSideDifference(char *obj) {
    char text[64];
    char number[32];
    char *buf;
    char *str = gOv006_CardStore;
    buf = G2S_GetBG3CharPtr();
    int diff = data_ov006_02257428[0x36] - data_ov006_02257428[0x3b];
    int width,x,y;
    MIi_CpuClearFast(0,buf+0x40,0x1000);
    Text_SetLanguage(gSave.mode);
    if (gSave.mode == 0) Text_SetSpacing(obj+4,9,0);
    else Text_SetSpaceWidth((state_02001d98_t *)(obj+4),5);
    if (gSave.mode != 0) str = GameText_Get(0x479);
    else if (diff == 0) str = GameText_Get(0x476);
    else if (diff < 0) {
        if (gSave.mode == 0) Ov006_PrintWideNumber((int)str,(int)number,diff < 0 ? -diff : diff);
        else Ov006_PrintNumber((int)str,(int)number,diff < 0 ? -diff : diff);
        OS_SPrintf(text,GameText_Get(0x477),number);
        str = text;
    } else {
        if (gSave.mode == 0) Ov006_PrintWideNumber((int)str,(int)number,diff);
        else Ov006_PrintNumber((int)str,(int)number,diff);
        OS_SPrintf(text,GameText_Get(0x478),number);
        str = text;
    }
    if (gSave.mode == 0) width = Text_GetWidthWithAdvance((int)str,10,9);
    else width = Text_GetWidthWithSpaces(str,10,5);
    if (*(int *)(obj+0x74)) { x=165-width/2; y=7; }
    else { x=165-width/2; y=13; }
    Text_Draw((int)(obj+4),str,(int)(buf+0x40),x,y,10);
    if (*(int *)(obj+0x74) != 0) {
        str=GameText_Get(0x47a);
        if (gSave.mode == 0) width=Text_GetWidthWithAdvance((int)str,10,9);
        else width=Text_GetWidthWithSpaces(str,10,5);
        x=171-width;
        if (gSave.mode != 0) x+=16;
        Text_Draw((int)(obj+4),str,(int)(buf+0x40),x,22,10);
    }
    Text_SetSpacing(obj+4,0,0);
    Text_SetSpaceWidth((state_02001d98_t *)(obj+4),-1);
    return 1;
}




